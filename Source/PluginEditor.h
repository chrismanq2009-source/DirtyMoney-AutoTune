
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class DirtyMoneyAutoTuneAudioProcessorEditor
    : public juce::AudioProcessorEditor,
      private juce::Timer
{
public:
    explicit DirtyMoneyAutoTuneAudioProcessorEditor(
        DirtyMoneyAutoTuneAudioProcessor&);

    ~DirtyMoneyAutoTuneAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    DirtyMoneyAutoTuneAudioProcessor& audioProcessor;

    juce::Label logoLabel;
    juce::Label keyLabel;
    juce::Label scaleLabel;
    juce::Label presetLabel;

    juce::Label retuneLabel;
    juce::Label humanizeLabel;
    juce::Label flexLabel;

    juce::Slider retuneKnob;
    juce::Slider humanizeKnob;
    juce::Slider flexKnob;

    juce::ComboBox keySelector;
    juce::ComboBox scaleSelector;
    juce::ComboBox rangeSelector;

    juce::TextButton autoKeyButton { "AUTOKEY LISTEN" };
    juce::TextButton modernButton { "MODERN" };
    juce::TextButton classicButton { "CLASSIC" };

    juce::Colour backgroundColour { 0xfffff7fa };
    juce::Colour pinkColour { 0xffed4f91 };
    juce::Colour darkPinkColour { 0xffbd286b };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DirtyMoneyAutoTuneAudioProcessorEditor)
};
