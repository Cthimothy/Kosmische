#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

struct FactoryPreset
{
    juce::String name;
    std::vector<std::pair<juce::String, float>> values;   // real-world values, defaults for the rest
};

const std::vector<FactoryPreset>& getFactoryPresets();
void applyFactoryPreset (juce::AudioProcessorValueTreeState& state, int index);
