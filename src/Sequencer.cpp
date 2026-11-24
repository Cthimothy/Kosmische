#include "Sequencer.h"
#include "SynthEngine.h"
#include "Parameters.h"
#include <algorithm>

void Sequencer::prepare (double sr)
{
    sampleRate = sr;
    running = keyStarted = gateOpen = false;
    held.clear();
    currentStep = -1;
}

double Sequencer::samplesPerStep() const
{
    const double bpm = (params.sync && hostPlaying) ? hostBpm : (double) params.bpm;
    return sampleRate * 60.0 / (std::max (20.0, bpm) * stepsPerBeat (params.rate));
}

void Sequencer::setHostInfo (bool playing, double bpm, double ppq)
{
    hostPlaying = playing;
    hostBpm = bpm > 0 ? bpm : 120.0;
    hostSteps = ppq * stepsPerBeat (params.rate);

    if (! (params.sync && playing && running))
        return;

    // Phase-lock to the host's beat position
    const auto whole = (int64_t) std::floor (hostSteps);
    if (whole > absStep)
    {
        for (int n = 0; absStep < whole && n < 4; ++n, ++absStep)
            step = nextStep (step);
        absStep = whole;
        hit = -1;
        currentStep = step;
    }
    stepPos = whole < absStep ? 0.0 : (hostSteps - (double) whole) * samplesPerStep();
}

// ---------------------------------------------------------------------------
void Sequencer::keyDown (int note, SynthEngine& engine)
{
    held.erase (std::remove (held.begin(), held.end(), note), held.end());
    held.push_back (note);

    if (params.keyMode == 1)            // keys play the voice directly
    {
        engine.monoNoteOn (note, held.size() == 1);
        return;
    }

    root = *std::min_element (held.begin(), held.end());
    if (! running && ! params.run)
    {
        keyStarted = true;
        startRunning();
    }
}

void Sequencer::keyUp (int note, SynthEngine& engine)
{
    held.erase (std::remove (held.begin(), held.end(), note), held.end());

    if (params.keyMode == 1)
    {
        if (held.empty()) engine.monoNoteOff();
        else              engine.monoNoteOn (held.back(), false);   // legato back to previous key
        return;
    }

    if (! held.empty())
        root = *std::min_element (held.begin(), held.end());
}

void Sequencer::allKeysUp (SynthEngine& engine)
{
    held.clear();
    keyStarted = false;
    if (params.keyMode == 1) engine.monoNoteOff();
}

void Sequencer::startRunning()
{
    running = true;
    step = params.dir == 1 ? std::max (1, params.length) - 1 : 0;
    pingDir = 1;
    hit = -1;
    stepPos = 0;
    absStep = 0;

    if (params.sync && hostPlaying)
    {
        // Start in place within the bar so the pattern lines up with Bitwig
        const int len = std::max (1, params.length);
        absStep = (int64_t) std::floor (hostSteps);
        step = (int) (((absStep % len) + len) % len);
        stepPos = (hostSteps - std::floor (hostSteps)) * samplesPerStep();
    }
    currentStep = step;
}

void Sequencer::stop (SynthEngine& engine)
{
    running = false;
    keyStarted = false;
    if (gateOpen) engine.monoNoteOff();
    gateOpen = false;
    currentStep = -1;
}

int Sequencer::nextStep (int from)
{
    const int len = std::max (1, params.length);
    switch (params.dir)
    {
        case 1:  return (from - 1 + len) % len;
        case 2:
            if (len == 1) return 0;
            if (from + pingDir >= len || from + pingDir < 0) pingDir = -pingDir;
            return juce::jlimit (0, len - 1, from + pingDir);
        case 3:  return rng.nextInt (len);
        default: return (from + 1) % len;
    }
}

// ---------------------------------------------------------------------------
void Sequencer::processSample (SynthEngine& engine)
{
    if (lastRun && ! params.run)
        keyStarted = false;            // switching Run off also stops a latched sequence
    lastRun = params.run;

    // Should the sequence be running?
    bool want;
    if (params.keyMode == 1)  want = params.run;
    else                      want = params.run || ! held.empty() || (params.latch && keyStarted);
    if (params.sync && params.run) want = want && hostPlaying;   // Run + Sync follows Bitwig's transport

    if (want && ! running)  startRunning();
    if (! want && running) { stop (engine); return; }
    if (! running) return;

    const double sps = samplesPerStep();
    if (stepPos >= sps)
    {
        stepPos -= sps;
        step = nextStep (step);
        ++absStep;
        hit = -1;
        currentStep = step;
    }

    const int s = juce::jlimit (0, 15, step);
    const int ratchets = juce::jlimit (1, 4, params.ratchet[(size_t) s]);
    const double hitLen = sps / ratchets;
    const int h = juce::jlimit (0, ratchets - 1, (int) (stepPos / hitLen));
    const double inHit = stepPos - h * hitLen;

    if (h != hit)
    {
        hit = h;
        if (params.gate[(size_t) s])
        {
            const int note = juce::jlimit (0, 127, root + (params.octave - 2) * 12 + params.pitch[(size_t) s]);
            engine.monoNoteOn (note, true);
            gateOpen = true;
        }
        else if (gateOpen)
        {
            engine.monoNoteOff();
            gateOpen = false;
        }
    }

    if (gateOpen && params.gatePct < 99.5f && inHit >= hitLen * params.gatePct / 100.0)
    {
        engine.monoNoteOff();
        gateOpen = false;
    }

    stepPos += 1.0;
}
