cmake_minimum_required(VERSION 3.22)

project(Kosmische VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_subdirectory(external/JUCE)
add_subdirectory(external/clap-juce-extensions EXCLUDE_FROM_ALL)

set(KOSMISCHE_SOURCES
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
    src/Parameters.cpp
    src/Presets.cpp
    src/Sequencer.cpp
    src/SynthEngine.cpp
    src/Effects.cpp)

juce_add_plugin(Kosmische
    COMPANY_NAME "Kosmische"
    PRODUCT_NAME "Kosmische"
    PLUGIN_NAME "Kosmische"
    PLUGIN_MANUFACTURER_CODE Ksmc
    PLUGIN_CODE Ksm1
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Instrument Synth
    COPY_PLUGIN_AFTER_BUILD FALSE
    FORMATS Standalone VST3)

target_sources(Kosmische PRIVATE ${KOSMISCHE_SOURCES})
target_compile_definitions(Kosmische PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_DISPLAY_SPLASH_SCREEN=0)
target_link_libraries(Kosmische
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

clap_juce_extensions_plugin(TARGET Kosmische
    CLAP_ID "com.kosmische.kosmische"
    CLAP_FEATURES instrument synthesizer stereo)

# Offline test: renders presets to WAV + snapshots the UI
juce_add_console_app(KosmischeRender PRODUCT_NAME "KosmischeRender")
target_sources(KosmischeRender PRIVATE tools/RenderTest.cpp ${KOSMISCHE_SOURCES})
target_compile_definitions(KosmischeRender PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_STANDALONE_APPLICATION=1)
target_link_libraries(KosmischeRender PRIVATE
    juce::juce_audio_utils juce::juce_audio_formats juce::juce_dsp juce::juce_recommended_config_flags)

# Loads the built VST3 binary like a DAW would and checks it makes sound
juce_add_console_app(KosmischeHostTest PRODUCT_NAME "KosmischeHostTest")
target_sources(KosmischeHostTest PRIVATE tools/HostTest.cpp)
target_compile_definitions(KosmischeHostTest PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_PLUGINHOST_VST3=1)
target_link_libraries(KosmischeHostTest PRIVATE juce::juce_audio_processors juce::juce_recommended_config_flags)
