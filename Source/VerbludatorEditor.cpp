#include "VerbludatorProcessor.h"
#include "VerbludatorEditor.h"
#include "BinaryData.h"

VerbludatorAudioProcessorEditor::VerbludatorAudioProcessorEditor (VerbludatorAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (300, 400);

    // Drive knob
    driveSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    driveSlider.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
    driveSlider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF222222));
    driveSlider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF444444));
    driveSlider.setColour (juce::Slider::thumbColourId, juce::Colours::white.withAlpha(0.9f));
    driveSlider.setColour (juce::Slider::backgroundColourId, juce::Colour(0xFF111111));
    addAndMakeVisible (driveSlider);

    driveAttachment = std::make_unique<juce::SliderParameterAttachment>
        (*audioProcessor.driveParam, driveSlider, nullptr);

    driveLabel.setText ("NICHEBOCTb", juce::dontSendNotification);
    driveLabel.setFont (juce::Font ("Arial", 14.0f, juce::Font::bold));
    driveLabel.setJustificationType (juce::Justification::centred);
    driveLabel.setColour (juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    driveLabel.setColour (juce::Label::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (driveLabel);

    // Tone knob
    toneSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    toneSlider.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
    toneSlider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF222222));
    toneSlider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF444444));
    toneSlider.setColour (juce::Slider::thumbColourId, juce::Colours::white.withAlpha(0.9f));
    toneSlider.setColour (juce::Slider::backgroundColourId, juce::Colour(0xFF111111));
    addAndMakeVisible (toneSlider);

    toneAttachment = std::make_unique<juce::SliderParameterAttachment>
        (*audioProcessor.toneParam, toneSlider, nullptr);

    toneLabel.setText ("GORBATOCTb", juce::dontSendNotification);
    toneLabel.setFont (juce::Font ("Arial", 14.0f, juce::Font::bold));
    toneLabel.setJustificationType (juce::Justification::centred);
    toneLabel.setColour (juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    toneLabel.setColour (juce::Label::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (toneLabel);

    // Mode toggle
    modeButton.setButtonText ("Deep");
    modeButton.setColour (juce::ToggleButton::textColourId, juce::Colour(0xFFE0E0E0));
    modeButton.setColour (juce::ToggleButton::tickColourId, juce::Colour(0xFF44CC44));
    modeButton.setColour (juce::ToggleButton::tickDisabledColourId, juce::Colour(0xFF444444));
    addAndMakeVisible (modeButton);

    modeAttachment = std::make_unique<juce::ButtonParameterAttachment>
        (*audioProcessor.deepModeParam, modeButton, nullptr);

    modeLabel.setText ("Mode", juce::dontSendNotification);
    modeLabel.setFont (juce::Font ("Arial", 14.0f, juce::Font::bold));
    modeLabel.setJustificationType (juce::Justification::centred);
    modeLabel.setColour (juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    modeLabel.setColour (juce::Label::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (modeLabel);
}

VerbludatorAudioProcessorEditor::~VerbludatorAudioProcessorEditor() {}

void VerbludatorAudioProcessorEditor::paint (juce::Graphics& g)
{
    auto bgImage = juce::ImageFileFormat::loadFrom (
        BinaryData::design_jpg, BinaryData::design_jpgSize);

    if (bgImage.isValid())
    {
        g.drawImage (bgImage, getLocalBounds().toFloat(),
                     juce::RectanglePlacement::stretchToFit);
    }
    else
    {
        g.fillAll (juce::Colour(0xFF1A1A1A));
    }
}

void VerbludatorAudioProcessorEditor::resized()
{
    int knobSize = 70;
    int labelH = 20;
    int margin = 20;
    int bottomY = getHeight() - knobSize - margin;

    // Drive knob — bottom left
    driveLabel.setBounds (margin, bottomY - labelH - 4, knobSize, labelH);
    driveSlider.setBounds (margin, bottomY, knobSize, knobSize);

    // Tone knob — bottom right
    int rightX = getWidth() - knobSize - margin;
    toneLabel.setBounds (rightX, bottomY - labelH - 4, knobSize, labelH);
    toneSlider.setBounds (rightX, bottomY, knobSize, knobSize);

    // Mode toggle — centered, same level as knobs
    int modeW = 80;
    int modeH = 30;
    int modeX = (getWidth() - modeW) / 2;
    int modeY = bottomY + (knobSize - modeH) / 2;
    modeLabel.setBounds (modeX, bottomY - labelH - 4, modeW, labelH);
    modeButton.setBounds (modeX, modeY, modeW, modeH);
}
