// Offline smoke test: holds a chord on every preset (which starts the
// sequencer and plays the ensemble), writes WAVs, checks levels, snapshots the UI.
#include <juce_audio_formats/juce_audio_formats.h>
#include "../src/PluginProcessor.h"
#include "../src/Presets.h"
#include "../src/Parameters.h"

using namespace juce;

int main (int argc, char** argv)
{
    ScopedJuceInitialiser_GUI init;
    std::setvbuf (stdout, nullptr, _IONBF, 0);
    const File outDir = File::getCurrentWorkingDirectory().getChildFile (argc > 1 ? argv[1] : "renders");
    outDir.createDirectory();

    constexpr double sr = 48000.0;
    constexpr int block = 256;
    const int total = (int) (sr * 6.0);
    const int release = (int) (sr * 4.0);

    KosmischeProcessor proc;
    proc.setPlayConfigDetails (0, 2, sr, block);
    const auto& presets = getFactoryPresets();
    int failures = 0;

    for (int p = 0; p < (int) presets.size(); ++p)
    {
        proc.setCurrentProgram (p);
        proc.prepareToPlay (sr, block);

        AudioBuffer<float> out (2, total), buf (2, block);
        std::set<int> stepsSeen;
        const auto t0 = Time::getHighResolutionTicks();

        for (int pos = 0; pos < total; pos += block)
        {
            buf.clear();
            MidiBuffer midi;
            if (pos == 0)
                for (int n : { 48, 55, 63 }) midi.addEvent (MidiMessage::noteOn (1, n, (uint8) 100), 0);
            if (pos <= release && release < pos + block)
                for (int n : { 48, 55, 63 }) midi.addEvent (MidiMessage::noteOff (1, n), release - pos);
            proc.processBlock (buf, midi);
            for (int ch = 0; ch < 2; ++ch) out.copyFrom (ch, pos, buf, ch, 0, block);
            stepsSeen.insert (proc.getCurrentStep());
        }

        const double secs = Time::highResolutionTicksToSeconds (Time::getHighResolutionTicks() - t0);
        const float peak = out.getMagnitude (0, total);
        const float rms = out.getRMSLevel (0, 0, total);
        bool finite = true;
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < total; ++i)
                if (! std::isfinite (out.getSample (ch, i))) finite = false;

        const bool ok = finite && peak > 0.02f && peak < 1.0f;
        failures += ok ? 0 : 1;
        std::printf ("%-2d %-22s peak %.3f  rms %.3f  steps lit %2d  %5.1fx realtime  %s\n",
                     p, presets[(size_t) p].name.toRawUTF8(), peak, rms, (int) stepsSeen.size() - (stepsSeen.count (-1) ? 1 : 0),
                     6.0 / secs, ok ? "OK" : "CHECK");

        auto file = outDir.getChildFile (String (p).paddedLeft ('0', 2) + " " + presets[(size_t) p].name + ".wav");
        file.deleteFile();
        if (auto stream = std::unique_ptr<OutputStream> (file.createOutputStream()))
            if (auto writer = WavAudioFormat().createWriterFor (stream, AudioFormatWriterOptions{}.withSampleRate (sr)
                                                                            .withNumChannels (2).withBitsPerSample (16)))
                writer->writeFromAudioSampleBuffer (out, 0, total);
    }

    // UI snapshot
    proc.setCurrentProgram (3);
    std::unique_ptr<AudioProcessorEditor> editor (proc.createEditor());
    editor->setSize (1400, 912);
    editor->setVisible (true);
    auto img = editor->createComponentSnapshot (editor->getLocalBounds(), true, 1.0f);
    auto png = outDir.getChildFile ("ui.png");
    png.deleteFile();
    if (auto os = png.createOutputStream())
        PNGImageFormat().writeImageToStream (img, *os);

    std::printf ("\n%d preset(s) need checking. Output in %s\n", failures, outDir.getFullPathName().toRawUTF8());
    return failures == 0 ? 0 : 1;
}
