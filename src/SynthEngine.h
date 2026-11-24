#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <cmath>
#include <vector>

struct SynthParams
{
    std::array<int, 3>   oscWave { 0, 1, 0 }, oscOct { 2, 2, 1 };
    std::array<float, 3> oscFine { 0, 6, -4 }, oscLevel { 0.8f, 0.8f, 0.0f };
    float noise = 0, glideMs = 1;
    float cutoff = 600, reso = 0.45f, envAmt = 0.5f, keyTrack = 0.5f, drive = 0.3f;
    float fA = 2, fD = 180, fS = 0.1f, fR = 150;
    float aA = 2, aD = 300, aS = 0.6f, aR = 120;
    float padMix = 0.3f, padBright = 0.5f, padEnsemble = 0.7f, padWow = 0.3f, padAttack = 600, padRelease = 1500;
    int   padOctave = 1;
    float seqLevel = 0.8f, padLevel = 0.0f;
};

// Analog-style exponential ADSR
class Envelope
{
public:
    void setSampleRate (double sr) { sampleRate = sr; }
    void set (float aMs, float dMs, float s, float rMs)
    {
        attackCoef  = coef (aMs, 1.5);
        decayCoef   = coef (dMs, 4.6);
        releaseCoef = coef (rMs, 4.6);
        sustain = s;
    }
    void gateOn()  { stage = Attack; }
    void gateOff() { if (stage != Idle) stage = Release; }
    bool active() const { return stage != Idle; }

    float process()
    {
        switch (stage)
        {
            case Attack:
                value += (1.3 - value) * (1.0 - attackCoef);
                if (value >= 1.0) { value = 1.0; stage = Decay; }
                break;
            case Decay:   value = sustain + (value - sustain) * decayCoef; break;
            case Release:
                value *= releaseCoef;
                if (value < 1.0e-5) { value = 0.0; stage = Idle; }
                break;
            case Idle: break;
        }
        return (float) value;
    }

private:
    double coef (float ms, double k) const { return std::exp (-k / (std::max (0.5f, ms) * 0.001 * sampleRate)); }

    enum Stage { Idle, Attack, Decay, Release } stage = Idle;
    double value = 0, sustain = 0.5, attackCoef = 0, decayCoef = 0, releaseCoef = 0, sampleRate = 44100;
};

// 4-pole transistor-ladder low-pass (zero-delay-feedback, saturating input)
class LadderFilter
{
public:
    void reset() { s.fill (0.0); }
    float process (float x, double cutoffHz, double resonance, double drive, double sampleRate)
    {
        const double g = std::tan (juce::MathConstants<double>::pi * cutoffHz / sampleRate);
        const double G = g / (1.0 + g);
        const double k = resonance * 4.0;
        const double inv = 1.0 / (1.0 + g);
        const double S = G * G * G * s[0] * inv + G * G * s[1] * inv + G * s[2] * inv + s[3] * inv;
        const double G4 = G * G * G * G;

        double u = (x * (1.0 + 0.4 * k) - k * S) / (1.0 + k * G4);
        u = std::tanh (u * (1.0 + drive * 4.0)) / (1.0 + drive * 1.5);

        double y = u;
        for (auto& st : s)
        {
            const double v = (y - st) * G;
            y = v + st;
            st = y + v;
        }
        return (float) y;
    }

private:
    std::array<double, 4> s {};
};

// State-variable filter (TPT), used for tone and formants
class SVF
{
public:
    void set (double hz, double q, double sr)
    {
        g = std::tan (juce::MathConstants<double>::pi * std::min (hz, sr * 0.45) / sr);
        k = 1.0 / q;
        a1 = 1.0 / (1.0 + g * (g + k));
    }
    void process (double x, double& lp, double& bp)
    {
        const double v3 = x - ic2;
        const double v1 = a1 * ic1 + g * a1 * v3;
        const double v2 = ic2 + g * v1;
        ic1 = 2.0 * v1 - ic1;
        ic2 = 2.0 * v2 - ic2;
        lp = v2; bp = v1;
    }
    void reset() { ic1 = ic2 = 0; }
private:
    double g = 0, k = 1, a1 = 0, ic1 = 0, ic2 = 0;
};

class SynthEngine
{
public:
    void prepare (double sampleRate);
    void setParams (const SynthParams& p);

    // Sequencer / mono voice
    void monoNoteOn (int note, bool retrigger);
    void monoNoteOff();

    // Ensemble pad voices
    void padNoteOn (int note);
    void padNoteOff (int note);
    void allPadsOff();

    void renderSample (float& left, float& right);

private:
    static constexpr int numPadVoices = 10;

    struct PadVoice
    {
        int note = -1;
        bool held = false;
        double env = 0;
        uint64_t age = 0;
        std::array<double, 4> phase {};   // 3 string saws + choir saw
    };

    double sampleRate = 44100;
    SynthParams p;

    // Mono voice state
    int    monoNote = 48;
    double pitch = 48, targetPitch = 48;
    std::array<double, 3> oscPhase {};
    std::array<double, 3> oscRatio { 1, 1, 0.5 };
    Envelope filterEnv, ampEnv;
    LadderFilter ladder;
    juce::Random rng;
    double glideCoef = 0;

    // Pads
    std::array<PadVoice, numPadVoices> pads;
    uint64_t padAge = 0;
    double padAttackStep = 0, padReleaseCoef = 0;
    std::array<SVF, 3> formants;
    SVF toneL;
    std::vector<float> chorusBuf;
    int chorusWrite = 0;
    double lfoSlow = 0, lfoFast = 0, wowPhase1 = 0, wowPhase2 = 0;
};
