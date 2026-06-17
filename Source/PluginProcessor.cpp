#include "PluginProcessor.h"
#include "PluginEditor.h"

DigitalWhammyAudioProcessor::DigitalWhammyAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    pedalSmoother.reset(0.0f);
    mixSmoother.reset(1.0f);
}

DigitalWhammyAudioProcessor::~DigitalWhammyAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout DigitalWhammyAudioProcessor::createParameterLayout()
{
    juce::StringArray intervalChoices;
    for (int i = 0; i < static_cast<int>(whammy::Interval::count); ++i)
        intervalChoices.add(whammy::intervalName(static_cast<whammy::Interval>(i)));

    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { pedalParamId, 1 },
        "Expression Pedal",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel("pedal")));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { intervalParamId, 1 },
        "Interval",
        intervalChoices,
        static_cast<int>(whammy::Interval::oneOctUp)));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { modeParamId, 1 },
        "Mode",
        juce::StringArray { "Classic", "Chords" },
        1));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { mixParamId, 1 },
        "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
        1.0f,
        juce::AudioParameterFloatAttributes().withLabel("%")));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { bypassParamId, 1 },
        "Bypass",
        false));

    return { params.begin(), params.end() };
}

void DigitalWhammyAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    pitchShifter.prepare(sampleRate, samplesPerBlock);

    const auto smoothTime = 0.03;
    pedalSmoother.reset(sampleRate, smoothTime);
    mixSmoother.reset(sampleRate, smoothTime);

    pedalSmoother.setCurrentAndTargetValue(*apvts.getRawParameterValue(pedalParamId));
    mixSmoother.setCurrentAndTargetValue(*apvts.getRawParameterValue(mixParamId));
}

void DigitalWhammyAudioProcessor::releaseResources() {}

bool DigitalWhammyAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void DigitalWhammyAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const auto totalNumInputChannels = getTotalNumInputChannels();
    const auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    for (const auto metadata : midi)
    {
        const auto message = metadata.getMessage();

        if (message.isController() && message.getControllerNumber() == 11)
        {
            const auto value = static_cast<float>(message.getControllerValue()) / 127.0f;
            if (auto* pedalParam = apvts.getParameter(pedalParamId))
                pedalParam->setValueNotifyingHost(value);
        }
    }

    midi.clear();

    const auto bypassed = *apvts.getRawParameterValue(bypassParamId) > 0.5f;
    if (bypassed)
        return;

    const auto modeIndex = static_cast<int>(*apvts.getRawParameterValue(modeParamId));
    pitchShifter.setMode(modeIndex == 0 ? whammy::ShifterMode::classic : whammy::ShifterMode::chords);

    pedalSmoother.setTargetValue(*apvts.getRawParameterValue(pedalParamId));
    mixSmoother.setTargetValue(*apvts.getRawParameterValue(mixParamId));

    const auto intervalIndex = static_cast<int>(*apvts.getRawParameterValue(intervalParamId));
    const auto interval = static_cast<whammy::Interval>(intervalIndex);
    const auto isHarmony = whammy::isHarmonyInterval(interval);
    const auto targetSemitones = static_cast<float>(whammy::intervalSemitones(interval));

    const auto numSamples = buffer.getNumSamples();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const auto pedal = pedalSmoother.getNextValue();
        const auto mix = mixSmoother.getNextValue();
        const auto pitchRatio = whammy::semitonesToRatio(targetSemitones * pedal);

        pitchShifter.setPitchRatio(pitchRatio);

        for (int channel = 0; channel < totalNumOutputChannels; ++channel)
        {
            const auto dry = buffer.getSample(channel, sample);
            const auto wet = pitchShifter.processSample(channel, dry);

            float output = dry;

            if (pedal > 0.0001f)
            {
                if (isHarmony)
                {
                    const auto wetLevel = mix * pedal;
                    const auto dryLevel = 1.0f - wetLevel * 0.35f;
                    output = dry * dryLevel + wet * wetLevel;
                }
                else
                {
                    const auto wetLevel = mix * pedal;
                    output = dry * (1.0f - wetLevel) + wet * wetLevel;
                }
            }

            buffer.setSample(channel, sample, output);
        }
    }
}

juce::AudioProcessorEditor* DigitalWhammyAudioProcessor::createEditor()
{
    return new DigitalWhammyAudioProcessorEditor(*this);
}

void DigitalWhammyAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = apvts.copyState(); state.isValid())
    {
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
    }
}

void DigitalWhammyAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DigitalWhammyAudioProcessor();
}
