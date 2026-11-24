#include "Parameters.h"

using namespace juce;

namespace
{
    ParameterID id (const String& s) { return { s, 1 }; }

    String msText (float v)
    {
        return v >= 1000.0f ? String (v / 1000.0f, 2) + " s" : String ((int) v) + " ms";
    }

    std::unique_ptr<AudioParameterFloat> timeParam (const String& pid, const String& name, float maxMs, float def)
    {
        return std::make_unique<AudioParameterFloat> (id (pid), name, NormalisableRange<float> (1.0f, maxMs, 0.1f, 0.3f), def,
            AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return msText (v); }));
    }

    std::unique_ptr<AudioParameterFloat> unit (const String& pid, const String& name, float def)
    {
        return std::make_unique<AudioParameterFloat> (id (pid), name, NormalisableRange<float> (0.0f, 1.0f, 0.001f), def,
            AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return String (v * 10.0f, 1); }));
    }
}

AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    AudioProcessorValueTreeState::ParameterLayout l;

    // ---- Oscillators
    for (int n = 1; n <= 3; ++n)
    {
        const String o = "Osc " + String (n) + " ";
        l.add (std::make_unique<AudioParameterChoice> (id (PID::oscWave (n)), o + "Wave", Choices::oscWave, n == 2 ? 1 : 0));
        l.add (std::make_unique<AudioParameterChoice> (id (PID::oscOct (n)), o + "Range", Choices::footage, n == 3 ? 1 : 2));
        l.add (std::make_unique<AudioParameterFloat> (id (PID::oscFine (n)), o + "Fine", NormalisableRange<float> (-50.0f, 50.0f, 0.1f),
                                                       n == 1 ? 0.0f : (n == 2 ? 6.0f : -4.0f),
                                                       AudioParameterFloatAttributes().withLabel ("ct")));
        l.add (unit (PID::oscLevel (n), o + "Level", n == 3 ? 0.0f : 0.8f));
    }
    l.add (unit (PID::noise, "Noise", 0.0f));
    l.add (timeParam (PID::glide, "Glide", 2000.0f, 1.0f));

    // ---- Filter
    l.add (std::make_unique<AudioParameterFloat> (id (PID::cutoff), "Cutoff", NormalisableRange<float> (30.0f, 16000.0f, 0.1f, 0.25f), 600.0f,
        AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) {
            return v >= 1000.0f ? String (v / 1000.0f, 1) + " kHz" : String ((int) v) + " Hz"; })));
    l.add (unit (PID::reso, "Emphasis", 0.45f));
    l.add (unit (PID::envAmt, "Contour Amount", 0.5f));
    l.add (unit (PID::keyTrack, "Keyboard Track", 0.5f));
    l.add (unit (PID::drive, "Drive", 0.3f));

    // ---- Envelopes
    l.add (timeParam (PID::fA, "Filter Attack", 5000.0f, 2.0f));
    l.add (timeParam (PID::fD, "Filter Decay", 5000.0f, 180.0f));
    l.add (unit (PID::fS, "Filter Sustain", 0.1f));
    l.add (timeParam (PID::fR, "Filter Release", 5000.0f, 150.0f));
    l.add (timeParam (PID::aA, "Amp Attack", 5000.0f, 2.0f));
    l.add (timeParam (PID::aD, "Amp Decay", 5000.0f, 300.0f));
    l.add (unit (PID::aS, "Amp Sustain", 0.6f));
    l.add (timeParam (PID::aR, "Amp Release", 5000.0f, 120.0f));

    // ---- Ensemble
    l.add (unit (PID::padMix, "Strings/Choir", 0.3f));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::padOctave), "Ensemble Range", Choices::padOctave, 1));
    l.add (unit (PID::padBright, "Ensemble Tone", 0.5f));
    l.add (unit (PID::padEnsemble, "Ensemble Chorus", 0.7f));
    l.add (unit (PID::padWow, "Tape Wow", 0.3f));
    l.add (timeParam (PID::padAttack, "Ensemble Attack", 8000.0f, 600.0f));
    l.add (timeParam (PID::padRelease, "Ensemble Release", 10000.0f, 1500.0f));

    // ---- Mixer
    l.add (unit (PID::seqLevel, "Sequencer Voice Level", 0.8f));
    l.add (unit (PID::padLevel, "Ensemble Level", 0.0f));
    l.add (std::make_unique<AudioParameterFloat> (id (PID::master), "Master", NormalisableRange<float> (-30.0f, 6.0f, 0.1f), -3.0f,
                                                   AudioParameterFloatAttributes().withLabel ("dB")));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::keyMode), "Keys", Choices::keyMode, 0));

    // ---- Effects
    l.add (std::make_unique<AudioParameterBool> (id (PID::phaserOn), "Phaser On", false));
    l.add (std::make_unique<AudioParameterFloat> (id (PID::phaserRate), "Phaser Rate", NormalisableRange<float> (0.02f, 5.0f, 0.001f, 0.35f), 0.15f,
                                                   AudioParameterFloatAttributes().withLabel ("Hz")));
    l.add (unit (PID::phaserDepth, "Phaser Depth", 0.7f));
    l.add (unit (PID::phaserFb, "Phaser Feedback", 0.5f));
    l.add (std::make_unique<AudioParameterBool> (id (PID::echoOn), "Echo On", true));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::echoTime), "Echo Time", Choices::echoTime, 2));
    l.add (unit (PID::echoFb, "Echo Repeats", 0.45f));
    l.add (unit (PID::echoWow, "Echo Wow & Flutter", 0.3f));
    l.add (unit (PID::echoMix, "Echo Mix", 0.3f));
    l.add (std::make_unique<AudioParameterBool> (id (PID::verbOn), "Reverb On", true));
    l.add (unit (PID::verbSize, "Reverb Size", 0.8f));
    l.add (unit (PID::verbDamp, "Reverb Damping", 0.5f));
    l.add (unit (PID::verbMix, "Reverb Mix", 0.25f));

    // ---- Sequencer
    l.add (std::make_unique<AudioParameterBool> (id (PID::seqRun), "Run", false));
    l.add (std::make_unique<AudioParameterBool> (id (PID::seqLatch), "Latch", true));
    l.add (std::make_unique<AudioParameterBool> (id (PID::seqSync), "Host Sync", false));
    l.add (std::make_unique<AudioParameterFloat> (id (PID::seqBpm), "Tempo", NormalisableRange<float> (30.0f, 240.0f, 0.1f), 118.0f,
                                                   AudioParameterFloatAttributes().withLabel ("BPM")));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::seqRate), "Rate", Choices::seqRate, 3));
    l.add (std::make_unique<AudioParameterInt> (id (PID::seqLength), "Length", 1, PID::steps, 16));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::seqDir), "Direction", Choices::seqDir, 0));
    l.add (std::make_unique<AudioParameterFloat> (id (PID::seqGate), "Gate Length", NormalisableRange<float> (5.0f, 100.0f, 0.1f), 50.0f,
                                                   AudioParameterFloatAttributes().withLabel ("%")));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::seqOctave), "Sequence Octave", Choices::seqOctave, 1));
    l.add (std::make_unique<AudioParameterChoice> (id (PID::seqScale), "Random Scale", Choices::seqScale, 0));

    static constexpr int defaultPattern[] { 0, 12, 0, 7, 0, 12, 3, 10, 0, 12, 0, 7, 15, 12, 10, 7 };
    for (int i = 0; i < PID::steps; ++i)
    {
        const String s = "Step " + String (i + 1) + " ";
        l.add (std::make_unique<AudioParameterInt> (id (PID::stepPitch (i)), s + "Pitch", -24, 24, defaultPattern[i],
            AudioParameterIntAttributes().withStringFromValueFunction ([] (int v, int) { return (v > 0 ? "+" : "") + String (v); })));
        l.add (std::make_unique<AudioParameterBool> (id (PID::stepGate (i)), s + "Gate", true));
        l.add (std::make_unique<AudioParameterInt> (id (PID::stepRatchet (i)), s + "Ratchet", 1, 4, 1,
            AudioParameterIntAttributes().withStringFromValueFunction ([] (int v, int) { return String (v) + "x"; })));
    }

    return l;
}
