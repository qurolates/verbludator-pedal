#pragma once

#include "VerbludatorProcessor.h"

class VerbludatorAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    VerbludatorAudioProcessorEditor (VerbludatorAudioProcessor&);
    ~VerbludatorAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    VerbludatorAudioProcessor& audioProcessor;

    juce::Slider driveSlider;
    juce::Slider toneSlider;
    juce::ToggleButton modeButton;

    juce::Label driveLabel;
    juce::Label toneLabel;
    juce::Label modeLabel;

    std::unique_ptr<juce::SliderParameterAttachment> driveAttachment;
    std::unique_ptr<juce::SliderParameterAttachment> toneAttachment;
    std::unique_ptr<juce::ButtonParameterAttachment> modeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VerbludatorAudioProcessorEditor)
};
