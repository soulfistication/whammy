#include "PluginEditor.h"
#include "WhammyIntervals.h"

DigitalWhammyAudioProcessorEditor::DigitalWhammyAudioProcessorEditor(DigitalWhammyAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    titleLabel.setText("DIGITAL WHAMMY", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(22.0f).withStyle("Bold"));
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffff4444));
    addAndMakeVisible(titleLabel);

    intervalLabel.setText("INTERVAL", juce::dontSendNotification);
    intervalLabel.setJustificationType(juce::Justification::centred);
    intervalLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.85f));
    addAndMakeVisible(intervalLabel);

    modeLabel.setText("MODE", juce::dontSendNotification);
    modeLabel.setJustificationType(juce::Justification::centred);
    modeLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.85f));
    addAndMakeVisible(modeLabel);

    mixLabel.setText("MIX", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    mixLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.85f));
    addAndMakeVisible(mixLabel);

    for (int i = 0; i < static_cast<int>(whammy::Interval::count); ++i)
        intervalBox.addItem(whammy::intervalName(static_cast<whammy::Interval>(i)), i + 1);

    intervalBox.setSelectedId(static_cast<int>(whammy::Interval::oneOctUp) + 1);
    addAndMakeVisible(intervalBox);

    modeBox.addItem("Classic", 1);
    modeBox.addItem("Chords", 2);
    modeBox.setSelectedId(2);
    addAndMakeVisible(modeBox);

    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 18);
    mixSlider.setRange(0.0, 1.0, 0.001);
    mixSlider.setValue(1.0);
    mixSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff4444));
    mixSlider.setColour(juce::Slider::thumbColourId, juce::Colours::white);
    addAndMakeVisible(mixSlider);

    bypassButton.setClickingTogglesState(true);
    bypassButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffff4444));
    bypassButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff333333));
    bypassButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    bypassButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    addAndMakeVisible(bypassButton);

    addAndMakeVisible(pedalSlider);

    pedalAttachment = std::make_unique<Attachment>(audioProcessor.getAPVTS(),
                                                   DigitalWhammyAudioProcessor::pedalParamId,
                                                   pedalSlider);
    intervalAttachment = std::make_unique<ComboAttachment>(audioProcessor.getAPVTS(),
                                                             DigitalWhammyAudioProcessor::intervalParamId,
                                                             intervalBox);
    modeAttachment = std::make_unique<ComboAttachment>(audioProcessor.getAPVTS(),
                                                         DigitalWhammyAudioProcessor::modeParamId,
                                                         modeBox);
    mixAttachment = std::make_unique<Attachment>(audioProcessor.getAPVTS(),
                                                 DigitalWhammyAudioProcessor::mixParamId,
                                                 mixSlider);
    bypassAttachment = std::make_unique<ButtonAttachment>(audioProcessor.getAPVTS(),
                                                            DigitalWhammyAudioProcessor::bypassParamId,
                                                            bypassButton);

    setSize(480, 360);
}

DigitalWhammyAudioProcessorEditor::~DigitalWhammyAudioProcessorEditor() = default;

void DigitalWhammyAudioProcessorEditor::paint(juce::Graphics& g)
{
    juce::ColourGradient background(juce::Colour(0xff121212), 0.0f, 0.0f,
                                    juce::Colour(0xff1f1f1f), 0.0f, static_cast<float>(getHeight()), false);
    g.setGradientFill(background);
    g.fillAll();

    auto panel = getLocalBounds().reduced(16, 12).toFloat();
    g.setColour(juce::Colour(0xff2a2a2a));
    g.fillRoundedRectangle(panel, 10.0f);
    g.setColour(juce::Colour(0xff444444));
    g.drawRoundedRectangle(panel, 10.0f, 1.5f);

    g.setColour(juce::Colours::white.withAlpha(0.15f));
    g.setFont(juce::FontOptions(10.0f));
    g.drawText("Pitch shift up to 2 octaves  |  Classic & Chords modes  |  MIDI CC11 = pedal",
               getLocalBounds().removeFromBottom(22),
               juce::Justification::centred);
}

void DigitalWhammyAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced(24, 20);
    titleLabel.setBounds(bounds.removeFromTop(34));

    auto bottomRow = bounds.removeFromBottom(34);
    bypassButton.setBounds(bottomRow.withSizeKeepingCentre(120, 28));

    auto pedalArea = bounds.removeFromLeft(110);
    pedalSlider.setBounds(pedalArea.reduced(8, 8));

    auto controls = bounds.reduced(12, 8);
    auto intervalArea = controls.removeFromTop(70);
    intervalLabel.setBounds(intervalArea.removeFromTop(18));
    intervalBox.setBounds(intervalArea.reduced(0, 4));

    auto modeArea = controls.removeFromTop(70);
    modeLabel.setBounds(modeArea.removeFromTop(18));
    modeBox.setBounds(modeArea.reduced(0, 4));

    auto mixArea = controls;
    mixLabel.setBounds(mixArea.removeFromTop(18));
    mixSlider.setBounds(mixArea);
}
