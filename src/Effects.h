#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <vector>

struct FxParams
{
    bool  phaserOn = false; float phaserRate = 0.15f, phaserDepth = 0.7f, phaserFb = 0.5f;
    bool  echoOn = true;    double echoSeconds = 0.38; float echoFb = 0.45f, echoWow = 0.3f, echoMix = 0.3f;
    bool  verbOn = true;    float verbSize = 0.8f, verbDamp = 0.5f, verbMix = 0.25f;
};

// Six-stage, slowly sweeping stereo phaser
class Phaser
{
public:
    void prepare (double sr) { sampleRate = sr; for (auto& c : z) c.fill (0.0f); fbL = fbR = 0; phase = 0; }
    void process (juce::AudioBuffer<float>& buf, const FxParams& p);
private:
    double sampleRate = 44100, phase = 0;
    std::array<std::array<float, 6>, 2> z {};
    float fbL = 0, fbR = 0;
};

// Tape echo: wow & flutter on the playback head, darker and dirtier each repeat
class TapeEcho
{
public:
    void prepare (double sr);
    void process (juce::AudioBuffer<float>& buf, const FxParams& p);
private:
    double sampleRate = 44100, smoothedDelay = 0, wow = 0, flutter = 0;
    std::vector<float> lineL, lineR;
    int write = 0;
    float lpL = 0, lpR = 0, hpL = 0, hpR = 0;
};

class Effects
{
public:
    void prepare (double sr, int block);
    void process (juce::AudioBuffer<float>& buf, const FxParams& p);
private:
    Phaser phaser;
    TapeEcho echo;
    juce::Reverb reverb;
};
