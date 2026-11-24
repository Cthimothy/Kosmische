#include "Effects.h"
#include <cmath>

namespace { constexpr double twoPi = juce::MathConstants<double>::twoPi; }

// ---------------------------------------------------------------------------
void Phaser::process (juce::AudioBuffer<float>& buf, const FxParams& p)
{
    auto* L = buf.getWritePointer (0);
    auto* R = buf.getWritePointer (1);
    const int n = buf.getNumSamples();

    for (int i = 0; i < n; ++i)
    {
        phase += p.phaserRate / sampleRate;
        if (phase >= 1.0) phase -= 1.0;

        float* io[2] = { L + i, R + i };
        float* fb[2] = { &fbL, &fbR };
        for (int ch = 0; ch < 2; ++ch)
        {
            // Right channel sweeps a quarter cycle later for width
            const double lfo = 0.5 - 0.5 * std::cos (twoPi * (phase + ch * 0.25));
            const double hz  = 180.0 * std::pow (2.0, lfo * (1.0 + p.phaserDepth * 4.5));
            const double t   = std::tan (juce::MathConstants<double>::pi * std::min (hz, sampleRate * 0.45) / sampleRate);
            const float  a   = (float) ((t - 1.0) / (t + 1.0));

            const float dry = *io[ch];
            float x = dry + *fb[ch] * p.phaserFb * 0.85f;
            for (auto& s : z[(size_t) ch])
            {
                const float y = a * x + s;   // first-order all-pass
                s = x - a * y;
                x = y;
            }
            *fb[ch] = x;
            *io[ch] = 0.5f * (dry + x);
        }
    }
}

// ---------------------------------------------------------------------------
void TapeEcho::prepare (double sr)
{
    sampleRate = sr;
    lineL.assign ((size_t) (sr * 3.2), 0.0f);
    lineR.assign ((size_t) (sr * 3.2), 0.0f);
    write = 0;
    smoothedDelay = 0.3 * sr;
    lpL = lpR = hpL = hpR = 0;
}

void TapeEcho::process (juce::AudioBuffer<float>& buf, const FxParams& p)
{
    auto* L = buf.getWritePointer (0);
    auto* R = buf.getWritePointer (1);
    const int n = buf.getNumSamples();
    const int size = (int) lineL.size();
    const double target = juce::jlimit (0.01, 3.0, p.echoSeconds) * sampleRate;
    const float lpA = (float) std::exp (-twoPi * 3200.0 / sampleRate);
    const float hpA = (float) std::exp (-twoPi * 90.0 / sampleRate);

    auto read = [size] (const std::vector<float>& line, double pos)
    {
        while (pos < 0) pos += size;
        const int i0 = (int) pos % size;
        const double fr = pos - std::floor (pos);
        return (float) (line[(size_t) i0] * (1.0 - fr) + line[(size_t) ((i0 + 1) % size)] * fr);
    };

    for (int i = 0; i < n; ++i)
    {
        // Tape speed drifts toward a new time like a real motor (pitch-bends on change)
        smoothedDelay += (target - smoothedDelay) * 0.00008;
        wow     = std::fmod (wow + 0.45 / sampleRate, 1.0);
        flutter = std::fmod (flutter + 6.3 / sampleRate, 1.0);
        const double mod = p.echoWow * sampleRate * (0.0022 * std::sin (twoPi * wow) + 0.00025 * std::sin (twoPi * flutter));

        const float dL = read (lineL, write - smoothedDelay - mod);
        const float dR = read (lineR, write - smoothedDelay * 1.012 - mod);

        // Feedback path: dull the highs, cut the lows, saturate like tape
        lpL = dL + (lpL - dL) * lpA;  lpR = dR + (lpR - dR) * lpA;
        hpL = lpL + (hpL - lpL) * hpA; hpR = lpR + (hpR - lpR) * hpA;
        const float fbL = std::tanh ((lpL - hpL) * p.echoFb * 1.1f);
        const float fbR = std::tanh ((lpR - hpR) * p.echoFb * 1.1f);

        // Slight cross-feed spreads the repeats across the stereo field
        lineL[(size_t) write] = L[i] + 0.75f * fbL + 0.25f * fbR;
        lineR[(size_t) write] = R[i] + 0.75f * fbR + 0.25f * fbL;
        write = (write + 1) % size;

        L[i] += dL * p.echoMix * 1.4f;
        R[i] += dR * p.echoMix * 1.4f;
    }
}

// ---------------------------------------------------------------------------
void Effects::prepare (double sr, int)
{
    phaser.prepare (sr);
    echo.prepare (sr);
    reverb.setSampleRate (sr);
    reverb.reset();
}

void Effects::process (juce::AudioBuffer<float>& buf, const FxParams& p)
{
    if (p.phaserOn) phaser.process (buf, p);
    if (p.echoOn)   echo.process (buf, p);

    if (p.verbOn)
    {
        juce::Reverb::Parameters rp;
        rp.roomSize = 0.55f + p.verbSize * 0.44f;
        rp.damping  = p.verbDamp;
        rp.wetLevel = p.verbMix * 0.9f;
        rp.dryLevel = 1.0f - p.verbMix * 0.5f;
        rp.width    = 1.0f;
        reverb.setParameters (rp);
        reverb.processStereo (buf.getWritePointer (0), buf.getWritePointer (1), buf.getNumSamples());
    }
}
