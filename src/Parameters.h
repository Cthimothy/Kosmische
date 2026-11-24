#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace PID
{
    // ---- Sequencer voice: oscillators (n = 1..3)
    inline juce::String oscWave  (int n) { return "osc" + juce::String (n) + "Wave"; }
    inline juce::String oscOct   (int n) { return "osc" + juce::String (n) + "Oct"; }
    inline juce::String oscFine  (int n) { return "osc" + juce::String (n) + "Fine"; }
    inline juce::String oscLevel (int n) { return "osc" + juce::String (n) + "Level"; }
    inline constexpr auto noise    = "noise";
    inline constexpr auto glide    = "glide";

    // ---- Ladder filter
    inline constexpr auto cutoff   = "cutoff";
    inline constexpr auto reso     = "reso";
    inline constexpr auto envAmt   = "envAmt";
    inline constexpr auto keyTrack = "keyTrack";
    inline constexpr auto drive    = "drive";

    // ---- Envelopes
    inline constexpr auto fA = "fA", fD = "fD", fS = "fS", fR = "fR";
    inline constexpr auto aA = "aA", aD = "aD", aS = "aS", aR = "aR";

    // ---- String / choir ensemble
    inline constexpr auto padMix     = "padMix";      // 0 strings .. 1 choir
    inline constexpr auto padOctave  = "padOctave";
    inline constexpr auto padBright  = "padBright";
    inline constexpr auto padEnsemble= "padEnsemble";
    inline constexpr auto padWow     = "padWow";
    inline constexpr auto padAttack  = "padAttack";
    inline constexpr auto padRelease = "padRelease";

    // ---- Mixer / output
    inline constexpr auto seqLevel   = "seqLevel";
    inline constexpr auto padLevel   = "padLevel";
    inline constexpr auto master     = "master";
    inline constexpr auto keyMode    = "keyMode";

    // ---- Effects
    inline constexpr auto phaserOn   = "phaserOn";
    inline constexpr auto phaserRate = "phaserRate";
    inline constexpr auto phaserDepth= "phaserDepth";
    inline constexpr auto phaserFb   = "phaserFb";
    inline constexpr auto echoOn     = "echoOn";
    inline constexpr auto echoTime   = "echoTime";
    inline constexpr auto echoFb     = "echoFb";
    inline constexpr auto echoWow    = "echoWow";
    inline constexpr auto echoMix    = "echoMix";
    inline constexpr auto verbOn     = "verbOn";
    inline constexpr auto verbSize   = "verbSize";
    inline constexpr auto verbDamp   = "verbDamp";
    inline constexpr auto verbMix    = "verbMix";

    // ---- Sequencer
    inline constexpr auto seqRun     = "seqRun";
    inline constexpr auto seqLatch   = "seqLatch";
    inline constexpr auto seqSync    = "seqSync";
    inline constexpr auto seqBpm     = "seqBpm";
    inline constexpr auto seqRate    = "seqRate";
    inline constexpr auto seqLength  = "seqLength";
    inline constexpr auto seqDir     = "seqDir";
    inline constexpr auto seqGate    = "seqGate";
    inline constexpr auto seqOctave  = "seqOctave";
    inline constexpr auto seqScale   = "seqScale";
    inline constexpr int  steps      = 16;
    inline juce::String stepPitch   (int i) { return "step" + juce::String (i + 1) + "Pitch"; }
    inline juce::String stepGate    (int i) { return "step" + juce::String (i + 1) + "Gate"; }
    inline juce::String stepRatchet (int i) { return "step" + juce::String (i + 1) + "Ratchet"; }
}

namespace Choices
{
    inline const juce::StringArray oscWave   { "Saw", "Square", "Triangle", "Pulse" };
    inline const juce::StringArray footage   { "32'", "16'", "8'", "4'", "2'" };          // organ-style octave
    inline const juce::StringArray padOctave { "16'", "8'", "4'" };
    inline const juce::StringArray keyMode   { "Transpose seq", "Play voice" };
    inline const juce::StringArray echoTime  { "1/16", "1/8", "3/16", "1/4", "3/8", "1/2" };
    inline const juce::StringArray seqRate   { "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32" };
    inline const juce::StringArray seqDir    { "Forward", "Backward", "Ping-pong", "Random" };
    inline const juce::StringArray seqOctave { "-2", "-1", "0", "+1", "+2" };
    inline const juce::StringArray seqScale  { "Minor", "Dorian", "Phrygian", "Minor pent.", "Harm. minor", "Chromatic" };
}

// Steps per quarter note for each seqRate choice
inline double stepsPerBeat (int rate)
{
    static constexpr double s[] { 1.0, 2.0, 3.0, 4.0, 6.0, 8.0 };
    return s[juce::jlimit (0, 5, rate)];
}

// Echo time in quarter notes for each echoTime choice
inline double echoBeats (int choice)
{
    static constexpr double b[] { 0.25, 0.5, 0.75, 1.0, 1.5, 2.0 };
    return b[juce::jlimit (0, 5, choice)];
}

// Scale degrees (semitones) for the randomiser
inline const std::vector<int>& scaleNotes (int scale)
{
    static const std::vector<std::vector<int>> s {
        { 0, 2, 3, 5, 7, 8, 10 },          // natural minor
        { 0, 2, 3, 5, 7, 9, 10 },          // dorian
        { 0, 1, 3, 5, 7, 8, 10 },          // phrygian
        { 0, 3, 5, 7, 10 },                // minor pentatonic
        { 0, 2, 3, 5, 7, 8, 11 },          // harmonic minor
        { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 } };
    return s[(size_t) juce::jlimit (0, 5, scale)];
}

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
