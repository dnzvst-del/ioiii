#include "PluginProcessor.h"
#include "PluginEditor.h"

IOIIIWolfAmpAudioProcessor::IOIIIWolfAmpAudioProcessor()
 : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
   parameters(*this, nullptr, "PARAMETERS", createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout IOIIIWolfAmpAudioProcessor::createParameterLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<AudioParameterFloat>("DRIVE", "Drive", NormalisableRange<float>(0.0f, 12.0f, 0.01f), 3.0f));
    p.add(std::make_unique<AudioParameterFloat>("TONE", "Tone", NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.65f));
    p.add(std::make_unique<AudioParameterFloat>("OUTPUT", "Output", NormalisableRange<float>(-24.0f, 6.0f, 0.01f), -2.0f));
    p.add(std::make_unique<AudioParameterFloat>("GATE", "Gate", NormalisableRange<float>(-80.0f, -20.0f, 0.1f), -60.0f));
    return p;
}

void IOIIIWolfAmpAudioProcessor::prepareToPlay(double, int) { toneStateL = toneStateR = 0.0f; }
bool IOIIIWolfAmpAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const
{
    return l.getMainInputChannelSet() == juce::AudioChannelSet::mono() || l.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void IOIIIWolfAmpAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const float drive = parameters.getRawParameterValue("DRIVE")->load();
    const float tone = parameters.getRawParameterValue("TONE")->load();
    const float out = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("OUTPUT")->load());
    const float gate = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("GATE")->load());
    const float norm = 1.0f / std::tanh(1.0f + drive);
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        float state = ch == 0 ? toneStateL : toneStateR;
        auto* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];
            if (std::abs(x) < gate) x = 0.0f;
            const float low = state += 0.035f * (x - state);
            const float bright = x - low;
            const float shaped = std::tanh(x * (1.0f + drive * 2.0f)) * norm;
            data[i] = (low * (1.0f - tone) + bright * tone + shaped * 0.35f) * out;
        }
        if (ch == 0) toneStateL = state; else toneStateR = state;
    }
}

juce::AudioProcessorEditor* IOIIIWolfAmpAudioProcessor::createEditor() { return new IOIIIWolfAmpAudioProcessorEditor(*this); }
void IOIIIWolfAmpAudioProcessor::getStateInformation(juce::MemoryBlock& d) { auto s = parameters.copyState(); std::unique_ptr<juce::XmlElement> xml(s.createXml()); copyXmlToBinary(*xml, d); }
void IOIIIWolfAmpAudioProcessor::setStateInformation(const void* data, int size) { std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size)); if (xml && xml->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*xml)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new IOIIIWolfAmpAudioProcessor(); }
