#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class IOIIIWolfAmpAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit IOIIIWolfAmpAudioProcessorEditor(IOIIIWolfAmpAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    IOIIIWolfAmpAudioProcessor& audioProcessor;
    juce::Slider drive, tone, output, gate;
    juce::Label driveLabel, toneLabel, outputLabel, gateLabel;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> driveAttach, toneAttach, outputAttach, gateAttach;
    void setupSlider(juce::Slider&, juce::Label&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IOIIIWolfAmpAudioProcessorEditor)
};
