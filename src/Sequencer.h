#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <atomic>
#include <vector>

class SynthEngine;

struct SeqParams
{
    bool  run = false, latch = true, sync = false;
    float bpm = 118, gatePct = 50;
    int   rate = 3, length = 16, dir = 0, octave = 1, keyMode = 0;
    std::array<int, 16>  pitch {};
    std::array<bool, 16> gate {};
    std::array<int, 16>  ratchet {};
};

// 16-step analog-style sequencer driving the mono voice. Keys transpose it.
class Sequencer
{
public:
    void prepare (double sampleRate);
    void setParams (const SeqParams& p) { params = p; }
    void setHostInfo (bool playing, double bpm, double ppq);

    void keyDown (int note, SynthEngine& engine);
    void keyUp (int note, SynthEngine& engine);
    void allKeysUp (SynthEngine& engine);

    void processSample (SynthEngine& engine);

    std::atomic<int> currentStep { -1 };   // for the step lamps (-1 = stopped)

private:
    void startRunning();
    void stop (SynthEngine& engine);
    int  nextStep (int from);
    double samplesPerStep() const;

    SeqParams params;
    double sampleRate = 44100;

    std::vector<int> held;        // keys held, in press order
    int  root = 48;               // transposition root (C3 = untransposed)
    bool running = false, keyStarted = false;
    int  step = 0, hit = -1, pingDir = 1;
    double stepPos = 0;
    bool gateOpen = false;

    bool hostPlaying = false, lastRun = false;
    double hostBpm = 120, hostSteps = 0;   // host position in steps
    int64_t absStep = 0;                    // steps advanced (for host phase lock)
    juce::Random rng;
};
