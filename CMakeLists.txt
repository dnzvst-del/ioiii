cmake_minimum_required(VERSION 3.22)
project(IOIII_WolfAmp VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(IOIII_WolfAmp
    COMPANY_NAME "DnZ Prodex"
    BUNDLE_ID "com.dnzprodex.ioiiiwolfamp"
    PLUGIN_MANUFACTURER_CODE DnZp
    PLUGIN_CODE Ioii
    FORMATS VST3 Standalone
    PRODUCT_NAME "IOIII Wolf Amp"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(IOIII_WolfAmp)

target_sources(IOIII_WolfAmp PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)
target_compile_features(IOIII_WolfAmp PRIVATE cxx_std_17)
target_compile_definitions(IOIII_WolfAmp PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(IOIII_WolfAmp PRIVATE juce::juce_audio_utils juce::juce_dsp PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
