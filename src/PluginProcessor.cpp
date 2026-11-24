#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Parameters.h"
#include "Presets.h"

using namespace juce;

KosmischeProcessor::KosmischeProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "Kosmische", createParameterLayout())
{
}

bool KosmischeProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == AudioChannelSet::stereo();
}

void KosmischeProcessor::prepareToPlay (double sr, int block)
{
    sampleRate = sr;
    readParams();
    engine.prepare (sr);
    sequencer.prepare (sr);
    effects.prepare (sr, block);
    keyboardState.reset();
}

void KosmischeProcessor::readParams()
{
    auto f = [this] (const String& id) { return state.getRawParameterValue (id)->load(); };
    auto i = [&f] (const String& id) { return (int) std::lround (f (id)); };
    auto b = [&f] (const String& id) { return f (id) >= 0.5f; };

    SynthParams p;
    for (int n = 0; n < 3; ++n)
    {
        p.oscWave[(size_t) n]  = i (PID::oscWave (n + 1));
        p.oscOct[(size_t) n]   = i (PID::oscOct (n + 1));
        p.oscFine[(size_t) n]  = f (PID::oscFine (n + 1));
        p.oscLevel[(size_t) n] = f (PID::oscLevel (n + 1));
    }
    p.noise = f (PID::noise);       p.glideMs = f (PID::glide);
    p.cutoff = f (PID::cutoff);     p.reso = f (PID::reso);       p.envAmt = f (PID::envAmt);
    p.keyTrack = f (PID::keyTrack); p.drive = f (PID::drive);
    p.fA = f (PID::fA); p.fD = f (PID::fD); p.fS = f (PID::fS); p.fR = f (PID::fR);
    p.aA = f (PID::aA); p.aD = f (PID::aD); p.aS = f (PID::aS); p.aR = f (PID::aR);
    p.padMix = f (PID::padMix);     p.padOctave = i (PID::padOctave); p.padBright = f (PID::padBright);
    p.padEnsemble = f (PID::padEnsemble); p.padWow = f (PID::padWow);
    p.padAttack = f (PID::padAttack);     p.padRelease = f (PID::padRelease);
    p.seqLevel = f (PID::seqLevel); p.padLevel = f (PID::padLevel);
    engine.setParams (p);

    SeqParams s;
    s.run = b (PID::seqRun);  s.latch = b (PID::seqLatch); s.sync = b (PID::seqSync);
    s.bpm = f (PID::seqBpm);  s.gatePct = f (PID::seqGate);
    s.rate = i (PID::seqRate); s.length = i (PID::seqLength); s.dir = i (PID::seqDir);
    s.octave = i (PID::seqOctave); s.keyMode = i (PID::keyMode);
    for (int k = 0; k < PID::steps; ++k)
    {
        s.pitch[(size_t) k]   = i (PID::stepPitch (k));
        s.gate[(size_t) k]    = b (PID::stepGate (k));
        s.ratchet[(size_t) k] = i (PID::stepRatchet (k));
    }
    sequencer.setParams (s);

    fxParams.phaserOn = b (PID::phaserOn);  fxParams.phaserRate = f (PID::phaserRate);
    fxParams.phaserDepth = f (PID::phaserDepth); fxParams.phaserFb = f (PID::phaserFb);
    fxParams.echoOn = b (PID::echoOn);      fxParams.echoFb = f (PID::echoFb);
    fxParams.echoWow = f (PID::echoWow);    fxParams.echoMix = f (PID::echoMix);
    fxParams.verbOn = b (PID::verbOn);      fxParams.verbSize = f (PID::verbSize);
    fxParams.verbDamp = f (PID::verbDamp);  fxParams.verbMix = f (PID::verbMix);

    // Echo time follows the sequencer tempo (or the host's, when synced)
    double bpm = s.bpm;
    if (s.sync)
        if (auto* ph = getPlayHead())
            if (auto pos = ph->getPosition())
                if (auto hb = pos->getBpm())
                    bpm = *hb;
    fxParams.echoSeconds = echoBeats (i (PID::echoTime)) * 60.0 / std::max (20.0, bpm);
}

void KosmischeProcessor::handleMidi (const MidiMessage& m)
{
    if (m.isNoteOn())
    {
        engine.padNoteOn (m.getNoteNumber());
        sequencer.keyDown (m.getNoteNumber(), engine);
    }
    else if (m.isNoteOff())
    {
        engine.padNoteOff (m.getNoteNumber());
        sequencer.keyUp (m.getNoteNumber(), engine);
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff())
    {
        engine.allPadsOff();
        sequencer.allKeysUp (engine);
    }
}

void KosmischeProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi)
{
    ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    keyboardState.processNextMidiBuffer (midi, 0, n, true);
    readParams();

    bool playing = false;
    double hostBpm = 120.0, ppq = 0.0;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            playing = pos->getIsPlaying();
            if (auto b = pos->getBpm())         hostBpm = *b;
            if (auto q = pos->getPpqPosition()) ppq = *q;
        }
    sequencer.setHostInfo (playing, hostBpm, ppq);

    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    auto it = midi.begin();

    for (int s = 0; s < n; ++s)
    {
        while (it != midi.end() && (*it).samplePosition <= s)
        {
            handleMidi ((*it).getMessage());
            ++it;
        }
        sequencer.processSample (engine);
        engine.renderSample (L[s], R[s]);
    }

    effects.process (buffer, fxParams);

    const float gain = Decibels::decibelsToGain (state.getRawParameterValue (PID::master)->load());
    for (int ch = 0; ch < 2; ++ch)
    {
        auto* d = buffer.getWritePointer (ch);
        for (int s = 0; s < n; ++s)
            d[s] = std::tanh (d[s] * gain);      // gentle output saturation, never clips harshly
    }
}

// ---------------------------------------------------------------------------
void KosmischeProcessor::randomisePattern()
{
    const auto& scale = scaleNotes ((int) std::lround (state.getRawParameterValue (PID::seqScale)->load()));
    auto set = [this] (const String& id, float v)
    {
        if (auto* p = state.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (v));
    };

    for (int i = 0; i < PID::steps; ++i)
    {
        // Berlin-style: lean on the root and octave, sprinkle in scale tones
        int pitch;
        const float r = rng.nextFloat();
        if (i == 0 || r < 0.25f)  pitch = 0;
        else if (r < 0.45f)       pitch = 12;
        else
        {
            pitch = scale[(size_t) rng.nextInt ((int) scale.size())];
            if (rng.nextFloat() < 0.35f) pitch += 12;
        }
        set (PID::stepPitch (i), (float) pitch);
        set (PID::stepGate (i), (i == 0 || rng.nextFloat() < 0.85f) ? 1.0f : 0.0f);
        const float rr = rng.nextFloat();
        set (PID::stepRatchet (i), rr < 0.8f ? 1.0f : (rr < 0.93f ? 2.0f : (rr < 0.98f ? 3.0f : 4.0f)));
    }
}

// ---------------------------------------------------------------------------
int KosmischeProcessor::getNumPrograms() { return (int) getFactoryPresets().size(); }

const String KosmischeProcessor::getProgramName (int index)
{
    const auto& p = getFactoryPresets();
    return isPositiveAndBelow (index, (int) p.size()) ? p[(size_t) index].name : String();
}

void KosmischeProcessor::setCurrentProgram (int index)
{
    if (! isPositiveAndBelow (index, getNumPrograms())) return;
    currentProgram = index;
    applyFactoryPreset (state, index);
}

void KosmischeProcessor::getStateInformation (MemoryBlock& dest)
{
    auto copy = state.copyState();
    copy.setProperty ("program", currentProgram.load(), nullptr);
    if (auto xml = copy.createXml())
        copyXmlToBinary (*xml, dest);
}

void KosmischeProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (state.state.getType()))
        {
            auto tree = ValueTree::fromXml (*xml);
            currentProgram = (int) tree.getProperty ("program", 0);
            state.replaceState (tree);
        }
}

AudioProcessorEditor* KosmischeProcessor::createEditor() { return new KosmischeEditor (*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new KosmischeProcessor(); }
