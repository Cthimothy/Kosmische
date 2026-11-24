#include "SynthEngine.h"

namespace
{
    constexpr double twoPi = juce::MathConstants<double>::twoPi;

    inline double blep (double t, double dt)
    {
        if (t < dt)       { t /= dt;             return t + t - t * t - 1.0; }
        if (t > 1.0 - dt) { t = (t - 1.0) / dt;  return t * t + t + t + 1.0; }
        return 0.0;
    }

    inline double wrap (double t) { return t - std::floor (t); }

    inline double saw (double t, double dt) { return 2.0 * t - 1.0 - blep (t, dt); }

    inline double pulse (double t, double dt, double width)
    {
        double v = t < width ? 1.0 : -1.0;
        v += blep (t, dt);
        v -= blep (wrap (t + 1.0 - width), dt);
        return v;
    }

    inline double osc (int wave, double t, double dt)
    {
        switch (wave)
        {
            case 0:  return saw (t, dt);
            case 1:  return pulse (t, dt, 0.5);
            case 2:  return 1.0 - 4.0 * std::abs (t - 0.5);
            default: return pulse (t, dt, 0.2);
        }
    }

    inline double noteHz (double note) { return 440.0 * std::pow (2.0, (note - 69.0) / 12.0); }
}

void SynthEngine::prepare (double sr)
{
    sampleRate = sr;
    filterEnv.setSampleRate (sr);
    ampEnv.setSampleRate (sr);
    ladder.reset();
    for (auto& v : pads) v = PadVoice();
    for (auto& f : formants) f.reset();
    toneL.reset();
    chorusBuf.assign ((size_t) (sr * 0.05) + 4, 0.0f);   // 50 ms
    chorusWrite = 0;
    setParams (p);
}

void SynthEngine::setParams (const SynthParams& np)
{
    p = np;
    filterEnv.set (p.fA, p.fD, p.fS, p.fR);
    ampEnv.set (p.aA, p.aD, p.aS, p.aR);

    for (int i = 0; i < 3; ++i)
        oscRatio[(size_t) i] = std::pow (2.0, (p.oscOct[(size_t) i] - 2) + p.oscFine[(size_t) i] / 1200.0);

    glideCoef = p.glideMs <= 1.5f ? 0.0 : std::exp (-3.0 / (p.glideMs * 0.001 * sampleRate));

    padAttackStep  = 1.0 / (std::max (1.0f, p.padAttack) * 0.001 * sampleRate);
    padReleaseCoef = std::exp (-4.6 / (std::max (1.0f, p.padRelease) * 0.001 * sampleRate));

    // Choir "aah" formants (fixed, like a real vocal tract)
    formants[0].set (730.0, 6.0, sampleRate);
    formants[1].set (1090.0, 8.0, sampleRate);
    formants[2].set (2440.0, 10.0, sampleRate);

    toneL.set (600.0 * std::pow (2.0, p.padBright * 4.5), 0.7, sampleRate);
}

// ---------------------------------------------------------------------------
void SynthEngine::monoNoteOn (int note, bool retrigger)
{
    monoNote = note;
    targetPitch = note;
    if (glideCoef == 0.0)
        pitch = note;
    if (retrigger || ! ampEnv.active())
    {
        filterEnv.gateOn();
        ampEnv.gateOn();
    }
}

void SynthEngine::monoNoteOff()
{
    filterEnv.gateOff();
    ampEnv.gateOff();
}

void SynthEngine::padNoteOn (int note)
{
    PadVoice* v = nullptr;
    for (auto& pv : pads)
        if (pv.note == note) { v = &pv; break; }

    if (v == nullptr)
    {
        uint64_t oldest = UINT64_MAX;
        for (auto& pv : pads)          // prefer an idle or quietest released voice
        {
            const uint64_t score = pv.note < 0 ? 0 : (pv.held ? pv.age + (1ull << 40) : pv.age);
            if (score < oldest) { oldest = score; v = &pv; }
        }
    }

    if (v->note != note)
        for (auto& ph : v->phase) ph = rng.nextDouble();   // free-running divide-down feel

    v->note = note;
    v->held = true;
    v->age = ++padAge;
}

void SynthEngine::padNoteOff (int note)
{
    for (auto& pv : pads)
        if (pv.note == note) pv.held = false;
}

void SynthEngine::allPadsOff()
{
    for (auto& pv : pads) pv.held = false;
}

// ---------------------------------------------------------------------------
void SynthEngine::renderSample (float& left, float& right)
{
    // ---- Sequencer voice
    pitch = glideCoef == 0.0 ? targetPitch : targetPitch + (pitch - targetPitch) * glideCoef;

    const double fenv = filterEnv.process();
    const double aenv = ampEnv.process();
    double mono = 0.0;

    if (aenv > 0.0 || ampEnv.active())
    {
        const double baseHz = noteHz (pitch);
        double mix = 0.0;
        for (int i = 0; i < 3; ++i)
        {
            const double dt = std::min (0.45, baseHz * oscRatio[(size_t) i] / sampleRate);
            auto& ph = oscPhase[(size_t) i];
            mix += osc (p.oscWave[(size_t) i], ph, dt) * p.oscLevel[(size_t) i];
            ph = wrap (ph + dt);
        }
        mix = mix * 0.45 + (rng.nextDouble() * 2.0 - 1.0) * p.noise * 0.5;

        const double fc = juce::jlimit (20.0, sampleRate * 0.42,
                                        p.cutoff * std::pow (2.0, p.envAmt * 7.0 * fenv + p.keyTrack * (pitch - 60.0) / 12.0));
        mono = ladder.process ((float) mix, fc, p.reso, p.drive, sampleRate) * aenv * p.seqLevel;
    }
    else
    {
        for (auto& ph : oscPhase) ph = wrap (ph + 0.001);   // keep oscillators drifting
    }

    // ---- Ensemble pads
    double strings = 0.0, choirRaw = 0.0;
    bool anyPad = false;

    if (p.padLevel > 0.0f)
    {
        wowPhase1 = wrap (wowPhase1 + 0.63 / sampleRate);
        wowPhase2 = wrap (wowPhase2 + 2.7 / sampleRate);
        const double wowCents = p.padWow * 14.0 * (std::sin (twoPi * wowPhase1) + 0.35 * std::sin (twoPi * wowPhase2));
        const double wowRatio = std::pow (2.0, wowCents / 1200.0);
        const double octShift = (p.padOctave - 1) * 12.0;

        for (auto& v : pads)
        {
            if (v.note < 0) continue;
            if (v.held) v.env = std::min (1.0, v.env + padAttackStep);
            else
            {
                v.env *= padReleaseCoef;
                if (v.env < 1.0e-4) { v.note = -1; v.env = 0; continue; }
            }
            anyPad = true;

            const double hz = noteHz (v.note + octShift) * wowRatio;
            static constexpr double ratio[] { 0.9960, 1.0040, 2.0, 1.0 };   // -7ct, +7ct, octave, choir
            static constexpr double gain[]  { 0.5,    0.5,    0.3, 1.0 };
            double sv = 0.0;
            for (int k = 0; k < 3; ++k)
            {
                const double dt = std::min (0.45, hz * ratio[k] / sampleRate);
                sv += saw (v.phase[(size_t) k], dt) * gain[k];
                v.phase[(size_t) k] = wrap (v.phase[(size_t) k] + dt);
            }
            const double dtc = std::min (0.45, hz / sampleRate);
            choirRaw += pulse (v.phase[3], dtc, 0.35) * v.env;
            v.phase[3] = wrap (v.phase[3] + dtc);
            strings += sv * v.env;
        }
    }

    double padL = 0.0, padR = 0.0;
    if (anyPad || p.padLevel > 0.0f)
    {
        double choir = 0.0, lp, bp;
        static constexpr double fGain[] { 1.0, 0.7, 0.35 };
        for (int i = 0; i < 3; ++i)
        {
            formants[(size_t) i].process (choirRaw, lp, bp);
            choir += bp * fGain[i];
        }

        double pad = strings * (1.0 - p.padMix) + choir * p.padMix * 1.0;
        toneL.process (pad, lp, bp);
        pad = lp * 0.18;

        // String-ensemble chorus: three modulated delay taps
        const int size = (int) chorusBuf.size();
        chorusBuf[(size_t) chorusWrite] = (float) pad;
        lfoSlow = wrap (lfoSlow + 0.55 / sampleRate);
        lfoFast = wrap (lfoFast + 6.1 / sampleRate);

        double taps[3];
        for (int t = 0; t < 3; ++t)
        {
            const double off = t / 3.0;
            const double mod = std::sin (twoPi * (lfoSlow + off)) + 0.12 * std::sin (twoPi * (lfoFast + off));
            const double delayMs = 7.0 + p.padEnsemble * 4.0 * mod;
            const double d = delayMs * 0.001 * sampleRate;
            double rp = chorusWrite - d;
            while (rp < 0) rp += size;
            const int i0 = (int) rp;
            const double fr = rp - i0;
            taps[t] = chorusBuf[(size_t) i0] * (1.0 - fr) + chorusBuf[(size_t) ((i0 + 1) % size)] * fr;
        }
        chorusWrite = (chorusWrite + 1) % size;

        const double wet = p.padEnsemble;
        padL = (pad * (1.0 - 0.6 * wet) + (taps[0] + 0.5 * taps[1]) * wet) * p.padLevel;
        padR = (pad * (1.0 - 0.6 * wet) + (taps[2] + 0.5 * taps[1]) * wet) * p.padLevel;
    }

    left  = (float) (mono + padL);
    right = (float) (mono + padR);
}
