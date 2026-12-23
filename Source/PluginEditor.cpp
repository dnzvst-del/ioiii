#include "PluginEditor.h"

IOIIIWolfAmpAudioProcessorEditor::IOIIIWolfAmpAudioProcessorEditor(IOIIIWolfAmpAudioProcessor& p)
 : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(620, 420);
    setupSlider(drive, driveLabel, "DRIVE");
    setupSlider(tone, toneLabel, "TONE");
    setupSlider(output, outputLabel, "OUTPUT");
    setupSlider(gate, gateLabel, "GATE");
    driveAttach = std::make_unique<SliderAttachment>(p.parameters, "DRIVE", drive);
    toneAttach = std::make_unique<SliderAttachment>(p.parameters, "TONE", tone);
    outputAttach = std::make_unique<SliderAttachment>(p.parameters, "OUTPUT", output);
    gateAttach = std::make_unique<SliderAttachment>(p.parameters, "GATE", gate);
}
void IOIIIWolfAmpAudioProcessorEditor::setupSlider(juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 22);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff65e879));
    s.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff263d32));
    s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffd5ffe0));
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff101913));
    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setColour(juce::Label::textColourId, juce::Colour(0xffa7eeb7));
    addAndMakeVisible(s); addAndMakeVisible(l);
}
void IOIIIWolfAmpAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff080d0a));
    g.setColour(juce::Colour(0xff14241a)); g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(12), 18.0f);
    g.setColour(juce::Colour(0xff65e879)); g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(12), 18.0f, 2.0f);
    g.setColour(juce::Colour(0xffd9ffe1)); g.setFont(juce::Font(juce::FontOptions(28.0f).withStyle("Bold")));
    g.drawFittedText("IOIII  /  WOLF AMP", 25, 22, 570, 42, juce::Justification::centred, 1);
    g.setColour(juce::Colour(0xff65e879)); g.setFont(juce::Font(13.0f));
    g.drawFittedText("GUITAR DRIVE • GREEN SIGNAL • VST3", 25, 63, 570, 22, juce::Justification::centred, 1);
    // Abstract wolf-eye emblem, drawn directly so no external image assets are required.
    g.setColour(juce::Colour(0xff193b27));
    juce::Path wolf; wolf.startNewSubPath(265, 100); wolf.lineTo(240, 142); wolf.lineTo(275, 135); wolf.lineTo(310, 142); wolf.lineTo(285, 100); wolf.closeSubPath(); g.fillPath(wolf);
    g.setColour(juce::Colour(0xffff303b)); g.fillEllipse(265, 119, 8, 5); g.fillEllipse(282, 119, 8, 5);
    g.setColour(juce::Colour(0xff779783)); g.setFont(12.0f); g.drawFittedText("SHAPE YOUR SOUND", 20, 374, 580, 18, juce::Justification::centred, 1);
}
void IOIIIWolfAmpAudioProcessorEditor::resized()
{
    const int w = 135, y = 165, h = 170;
    juce::Slider* sliders[] = { &drive, &tone, &output, &gate };
    juce::Label* labels[] = { &driveLabel, &toneLabel, &outputLabel, &gateLabel };
    for (int i = 0; i < 4; ++i) { const int x = 40 + i * 140; labels[i]->setBounds(x, y, w, 24); sliders[i]->setBounds(x, y + 24, w, h); }
}
