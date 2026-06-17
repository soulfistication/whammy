#pragma once

#include <JuceHeader.h>
#include "PitchShifter.h"
#include "WhammyIntervals.h"

class DigitalWhammyAudioProcessor : public juce::AudioProcessor
{
public:
    DigitalWhammyAudioProcessor();
    ~DigitalWhammyAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.1; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }

    static constexpr const char* pedalParamId = "pedal";
    static constexpr const char* intervalParamId = "interval";
    static constexpr const char* modeParamId = "mode";
    static constexpr const char* mixParamId = "mix";
    static constexpr const char* bypassParamId = "bypass";

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::AudioProcessorValueTreeState apvts;
    whammy::PitchShifter pitchShifter;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> pedalSmoother;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixSmoother;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DigitalWhammyAudioProcessor)
};
