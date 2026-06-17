#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class PedalSlider : public juce::Slider
{
public:
    PedalSlider()
    {
        setSliderStyle(juce::Slider::LinearVertical);
        setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        setRange(0.0, 1.0, 0.001);
        setValue(0.0);
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(8.0f, 4.0f);

        g.setColour(juce::Colour(0xff1a1a1a));
        g.fillRoundedRectangle(bounds, 6.0f);

        g.setColour(juce::Colour(0xff333333));
        g.drawRoundedRectangle(bounds, 6.0f, 2.0f);

        const auto travel = bounds.reduced(10.0f, 12.0f);
        const auto pedalHeight = travel.getHeight() * 0.22f;
        const auto pedalY = travel.getY() + (1.0f - static_cast<float>(getValue())) * (travel.getHeight() - pedalHeight);

        juce::Rectangle<float> pedal(travel.getX(), pedalY, travel.getWidth(), pedalHeight);
        juce::ColourGradient gradient(juce::Colour(0xffe8e8e8), pedal.getCentreX(), pedal.getY(),
                                      juce::Colour(0xff9a9a9a), pedal.getCentreX(), pedal.getBottom(), false);
        g.setGradientFill(gradient);
        g.fillRoundedRectangle(pedal, 4.0f);

        g.setColour(juce::Colour(0xff555555));
        g.drawRoundedRectangle(pedal, 4.0f, 1.0f);

        g.setColour(juce::Colours::white.withAlpha(0.8f));
        g.setFont(juce::FontOptions(11.0f));
        g.drawText("EXPRESSION", bounds.removeFromBottom(18.0f), juce::Justification::centred);
    }
};

class DigitalWhammyAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit DigitalWhammyAudioProcessorEditor(DigitalWhammyAudioProcessor&);
    ~DigitalWhammyAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    DigitalWhammyAudioProcessor& audioProcessor;

    PedalSlider pedalSlider;
    juce::ComboBox intervalBox;
    juce::ComboBox modeBox;
    juce::Slider mixSlider;
    juce::TextButton bypassButton { "BYPASS" };

    juce::Label titleLabel;
    juce::Label intervalLabel;
    juce::Label modeLabel;
    juce::Label mixLabel;

    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<Attachment> pedalAttachment;
    std::unique_ptr<ComboAttachment> intervalAttachment;
    std::unique_ptr<ComboAttachment> modeAttachment;
    std::unique_ptr<Attachment> mixAttachment;
    std::unique_ptr<ButtonAttachment> bypassAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DigitalWhammyAudioProcessorEditor)
};
