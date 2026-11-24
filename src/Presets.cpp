#include "Presets.h"
#include "Parameters.h"

using namespace PID;
using Values = std::vector<std::pair<juce::String, float>>;

namespace
{
    // Waves: 0 Saw, 1 Square, 2 Triangle, 3 Pulse.  Footage: 0=32' 1=16' 2=8' 3=4' 4=2'
    Values pattern (std::initializer_list<int> pitches, std::initializer_list<int> gates = {},
                    std::initializer_list<int> ratchets = {})
    {
        Values v;
        int i = 0;
        for (int p : pitches)  v.push_back ({ stepPitch (i++), (float) p });
        v.push_back ({ seqLength, (float) i });
        i = 0;
        for (int g : gates)    v.push_back ({ stepGate (i++), (float) g });
        i = 0;
        for (int r : ratchets) v.push_back ({ stepRatchet (i++), (float) r });
        return v;
    }

    FactoryPreset make (juce::String name, Values a, Values b = {})
    {
        a.insert (a.end(), b.begin(), b.end());
        return { std::move (name), std::move (a) };
    }
}

const std::vector<FactoryPreset>& getFactoryPresets()
{
    static const std::vector<FactoryPreset> presets
    {
        make ("Init Sequence", {}),

        make ("Pulsing Bassline", {
            { oscWave (1), 0 }, { oscWave (2), 1 }, { oscOct (2), 1 }, { oscLevel (2), 0.6f },
            { cutoff, 380 }, { reso, 0.55f }, { envAmt, 0.55f }, { fD, 160 }, { fS, 0.05f },
            { aD, 250 }, { aS, 0.5f }, { seqGate, 45 }, { seqBpm, 122 },
            { echoTime, 2 }, { echoFb, 0.4f }, { echoMix, 0.28f }, { verbMix, 0.2f } },
            pattern ({ 0, 0, 12, 0, 7, 0, 10, 12, 0, 0, 12, 0, 3, 0, 7, 10 })),

        make ("Cosmic Ostinato", {
            { oscWave (1), 1 }, { oscWave (2), 0 }, { oscFine (2), 8 }, { oscLevel (3), 0.4f }, { oscOct (3), 3 },
            { cutoff, 900 }, { reso, 0.62f }, { envAmt, 0.4f }, { fD, 220 }, { glide, 25 },
            { seqOctave, 2 }, { seqRate, 3 }, { seqBpm, 110 }, { seqGate, 60 },
            { phaserOn, 1 }, { phaserRate, 0.08f }, { echoTime, 4 }, { echoFb, 0.55f }, { echoMix, 0.35f },
            { verbSize, 0.9f }, { verbMix, 0.35f } },
            pattern ({ 0, 3, 7, 12, 15, 12, 7, 3, 0, 5, 8, 12, 17, 12, 8, 5 })),

        make ("Ratchet Machine", {
            { oscWave (1), 0 }, { oscWave (2), 0 }, { oscFine (2), -7 }, { oscOct (2), 1 },
            { cutoff, 520 }, { reso, 0.7f }, { envAmt, 0.6f }, { fD, 90 }, { fS, 0.0f }, { aD, 140 }, { aS, 0.3f },
            { drive, 0.6f }, { seqGate, 35 }, { seqBpm, 128 }, { echoTime, 1 }, { echoFb, 0.35f } },
            pattern ({ 0, 0, 12, 0, 0, 10, 0, 7, 0, 0, 12, 0, 15, 12, 10, 7 },
                     {}, { 1, 1, 2, 1, 1, 1, 3, 1, 1, 1, 2, 1, 1, 4, 1, 2 })),

        make ("Dark Drift", {
            { oscWave (1), 2 }, { oscWave (2), 0 }, { oscOct (1), 1 }, { oscOct (2), 2 }, { oscLevel (2), 0.35f },
            { cutoff, 260 }, { reso, 0.4f }, { envAmt, 0.35f }, { fA, 40 }, { fD, 600 }, { aA, 15 }, { aD, 800 },
            { seqRate, 1 }, { seqBpm, 96 }, { seqGate, 80 }, { glide, 60 }, { seqOctave, 1 },
            { padLevel, 0.35f }, { padMix, 0.7f }, { padOctave, 0 },
            { echoTime, 5 }, { echoFb, 0.5f }, { verbSize, 0.95f }, { verbMix, 0.4f } },
            pattern ({ 0, 0, 3, 0, -2, 0, 5, 3 }, { 1, 0, 1, 1, 1, 0, 1, 1 })),

        make ("Strings Over Sequence", {
            { oscWave (1), 0 }, { oscWave (2), 1 }, { cutoff, 450 }, { reso, 0.5f }, { envAmt, 0.5f },
            { padLevel, 0.55f }, { padMix, 0.15f }, { padEnsemble, 0.85f }, { padWow, 0.25f },
            { padAttack, 900 }, { padRelease, 2500 }, { seqBpm, 116 },
            { echoTime, 2 }, { echoMix, 0.25f }, { verbMix, 0.3f } },
            pattern ({ 0, 12, 0, 7, 0, 12, 3, 10, 0, 12, 0, 7, 15, 12, 10, 7 })),

        make ("Choir Cathedral", {
            { seqLevel, 0.0f }, { padLevel, 0.8f }, { padMix, 0.9f }, { padBright, 0.4f },
            { padAttack, 1800 }, { padRelease, 4500 }, { padWow, 0.4f },
            { echoOn, 0 }, { verbSize, 1.0f }, { verbDamp, 0.35f }, { verbMix, 0.5f } }),

        make ("Tape Strings", {
            { seqLevel, 0.0f }, { padLevel, 0.8f }, { padMix, 0.05f }, { padBright, 0.6f }, { padEnsemble, 0.9f },
            { padWow, 0.65f }, { padAttack, 400 }, { padRelease, 1800 },
            { phaserOn, 1 }, { phaserRate, 0.06f }, { phaserDepth, 0.5f }, { echoOn, 0 }, { verbMix, 0.35f } }),

        make ("Ladder Lead", {
            { keyMode, 1 }, { oscWave (1), 0 }, { oscWave (2), 0 }, { oscFine (2), 9 }, { oscOct (3), 3 },
            { oscWave (3), 1 }, { oscLevel (3), 0.3f },
            { cutoff, 1400 }, { reso, 0.55f }, { envAmt, 0.35f }, { fA, 30 }, { fD, 900 }, { fS, 0.4f },
            { aA, 10 }, { aS, 0.9f }, { aR, 400 }, { glide, 120 },
            { echoTime, 3 }, { echoFb, 0.5f }, { echoMix, 0.35f }, { verbMix, 0.35f } }),

        make ("Echo Cascade", {
            { oscWave (1), 3 }, { oscWave (2), 2 }, { oscOct (2), 3 }, { oscLevel (2), 0.4f },
            { cutoff, 1800 }, { reso, 0.35f }, { envAmt, 0.45f }, { fD, 120 }, { aD, 160 }, { aS, 0.0f },
            { seqOctave, 3 }, { seqRate, 3 }, { seqGate, 25 }, { seqBpm, 104 }, { seqDir, 2 },
            { echoTime, 2 }, { echoFb, 0.72f }, { echoWow, 0.45f }, { echoMix, 0.5f },
            { verbSize, 0.9f }, { verbMix, 0.4f } },
            pattern ({ 0, 7, 12, 15, 19, 15, 12, 7 })),

        make ("Phrygian Night", {
            { oscWave (1), 0 }, { oscWave (2), 1 }, { oscOct (2), 1 }, { cutoff, 340 }, { reso, 0.65f },
            { envAmt, 0.6f }, { fD, 200 }, { seqScale, 2 }, { seqBpm, 112 }, { seqGate, 50 },
            { padLevel, 0.3f }, { padMix, 0.6f }, { padOctave, 1 },
            { phaserOn, 1 }, { phaserRate, 0.05f }, { echoTime, 2 }, { echoFb, 0.45f }, { verbMix, 0.3f } },
            pattern ({ 0, 1, 0, 12, 0, 1, 7, 5, 0, 1, 0, 12, 3, 1, 0, -2 })),
    };
    return presets;
}

void applyFactoryPreset (juce::AudioProcessorValueTreeState& state, int index)
{
    const auto& presets = getFactoryPresets();
    if (! juce::isPositiveAndBelow (index, (int) presets.size()))
        return;

    for (auto* p : state.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            if (! rp->getParameterID().startsWith ("seqRun"))     // don't start/stop playback on preset change
                rp->setValueNotifyingHost (rp->getDefaultValue());

    for (const auto& [pid, value] : presets[(size_t) index].values)
        if (auto* rp = state.getParameter (pid))
            rp->setValueNotifyingHost (rp->convertTo0to1 (value));
}
