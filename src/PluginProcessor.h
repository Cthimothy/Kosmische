#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "SynthEngine.h"
#include "Sequencer.h"
#include "Effects.h"

class KosmischeProcessor : public juce::AudioProcessor
{
public:
    KosmischeProcessor();

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Kosmische"; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // UI helpers
    void randomisePattern();
    int  getCurrentStep() const { return sequencer.currentStep.load(); }

    juce::AudioProcessorValueTreeState state;
    juce::MidiKeyboardState keyboardState;
    std::atomic<int> currentProgram { 0 };

private:
    void readParams();
    void handleMidi (const juce::MidiMessage& m);

    SynthEngine engine;
    Sequencer sequencer;
    Effects effects;
    FxParams fxParams;
    double sampleRate = 44100;
    juce::Random rng;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KosmischeProcessor)
};
