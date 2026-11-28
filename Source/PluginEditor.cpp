
#include "PluginEditor.h"

DirtyMoneyAutoTuneAudioProcessorEditor::
DirtyMoneyAutoTuneAudioProcessorEditor(
    DirtyMoneyAutoTuneAudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p)
{
    setSize(1050, 650);

    auto setupLabel = [](juce::Label& label,
                         const juce::String& text,
                         float size)
    {
        label.setText(text, juce::dontSendNotification);
        label.setFont(juce::Font(size, juce::Font::bold));
        label.setColour(
            juce::Label::textColourId,
            juce::Colour(0xffbd286b));
    };

    setupLabel(logoLabel, "DirtyMoney", 29);
    setupLabel(keyLabel, "C", 105);
    setupLabel(scaleLabel, "MAJOR", 18);
    setupLabel(presetLabel, "POP VOCAL", 20);

    setupLabel(retuneLabel, "RETUNE SPEED", 15);
    setupLabel(humanizeLabel, "HUMANIZE", 15);
    setupLabel(flexLabel, "FLEX TUNE", 15);

    for (auto* label : {
        &logoLabel, &keyLabel, &scaleLabel,
        &presetLabel, &retuneLabel,
        &humanizeLabel, &flexLabel
    })
        addAndMakeVisible(label);

    auto setupKnob = [](juce::Slider& knob,
                        double minimum,
                        double maximum,
                        double initial)
    {
        knob.setSliderStyle(
            juce::Slider::RotaryHorizontalVerticalDrag);

        knob.setTextBoxStyle(
            juce::Slider::TextBoxBelow,
            false, 65, 25);

        knob.setRange(minimum, maximum, 0.1);
        knob.setValue(initial);

        knob.setColour(
            juce::Slider::rotarySliderFillColourId,
            juce::Colour(0xffed4f91));

        knob.setColour(
            juce::Slider::thumbColourId,
            juce::Colour(0xffbd286b));

        knob.setColour(
            juce::Slider::textBoxTextColourId,
            juce::Colour(0xffbd286b));

        knob.setColour(
            juce::Slider::textBoxBackgroundColourId,
            juce::Colours::white);

        knob.setColour(
            juce::Slider::textBoxOutlineColourId,
            juce::Colour(0xffffc5dc));
    };

    setupKnob(retuneKnob, 0.1, 100, 30);
    setupKnob(humanizeKnob, 0, 100, 10);
    setupKnob(flexKnob, 0, 100, 15);

    addAndMakeVisible(retuneKnob);
    addAndMakeVisible(humanizeKnob);
    addAndMakeVisible(flexKnob);

    rangeSelector.addItem("Soprano", 1);
    rangeSelector.addItem("Alto/Tenor", 2);
    rangeSelector.addItem("Baritone", 3);
    rangeSelector.addItem("Bass", 4);
    rangeSelector.setSelectedId(2);

    keySelector.addItem("C", 1);
    keySelector.addItem("C#", 2);
    keySelector.addItem("D", 3);
    keySelector.addItem("D#", 4);
    keySelector.addItem("E", 5);
    keySelector.addItem("F", 6);
    keySelector.addItem("F#", 7);
    keySelector.addItem("G", 8);
    keySelector.addItem("G#", 9);
    keySelector.addItem("A", 10);
    keySelector.addItem("A#", 11);
    keySelector.addItem("B", 12);
    keySelector.setSelectedId(1);

    scaleSelector.addItem("MAJOR", 1);
    scaleSelector.addItem("MINOR", 2);
    scaleSelector.addItem("CHROMATIC", 3);
    scaleSelector.setSelectedId(3);

    for (auto* combo : {
        &rangeSelector, &keySelector, &scaleSelector
    })
    {
        combo->setColour(
            juce::ComboBox::backgroundColourId,
            juce::Colours::white);

        combo->setColour(
            juce::ComboBox::textColourId,
            juce::Colour(0xffbd286b));

        combo->setColour(
            juce::ComboBox::outlineColourId,
            juce::Colour(0xffffb8d2));

        addAndMakeVisible(combo);
    }

    autoKeyButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(0xffed4f91));

    autoKeyButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white);

    addAndMakeVisible(autoKeyButton);

    modernButton.setColour(
        juce::TextButton::buttonColourId,
        pinkColour);

    classicButton.setColour(
        juce::TextButton::buttonColourId,
        darkPinkColour);

    addAndMakeVisible(modernButton);
    addAndMakeVisible(classicButton);

    modernButton.onClick = [this]
    {
        repaint();
    };

    classicButton.onClick = [this]
    {
        repaint();
    };

    startTimerHz(10);
}

DirtyMoneyAutoTuneAudioProcessorEditor::
~DirtyMoneyAutoTuneAudioProcessorEditor()
{
    stopTimer();
}

void DirtyMoneyAutoTuneAudioProcessorEditor::timerCallback()
{
    keyLabel.setText(
        keySelector.getText(),
        juce::dontSendNotification);

    scaleLabel.setText(
        scaleSelector.getText(),
        juce::dontSendNotification);

    repaint();
}

void DirtyMoneyAutoTuneAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.fillAll(juce::Colour(0xfffff7fa));

    g.setColour(juce::Colours::white);
    g.fillRoundedRectangle(
        12.0f, 12.0f,
        bounds.getWidth() - 24.0f,
        bounds.getHeight() - 24.0f,
        18.0f);

    g.setColour(juce::Colour(0xffffc5dc));
    g.drawRoundedRectangle(
        12.0f, 12.0f,
        bounds.getWidth() - 24.0f,
        bounds.getHeight() - 24.0f,
        18.0f, 2.0f);

    g.setColour(juce::Colour(0xffffe5ef));
    g.fillRoundedRectangle(
        28.0f, 100.0f, 650.0f, 490.0f, 14.0f);

    g.setColour(juce::Colour(0xffffe5ef));
    g.fillRoundedRectangle(
        700.0f, 100.0f, 330.0f, 490.0f, 14.0f);

    g.setColour(juce::Colour(0xffbd286b));
    g.setFont(juce::Font(17.0f, juce::Font::bold));
    g.drawText(
        "KEY & SCALE",
        35, 75, 300, 25,
        juce::Justification::left);

    g.setFont(juce::Font(15.0f));
    g.drawText(
        "VOCAL RANGE",
        350, 75, 250, 25,
        juce::Justification::left);

    g.setColour(juce::Colour(0xffed4f91));
    g.drawRoundedRectangle(
        45.0f, 220.0f, 615.0f, 125.0f,
        12.0f, 2.0f);

    g.setColour(juce::Colour(0xffffb8d2));
    g.fillRoundedRectangle(
        45.0f, 390.0f, 615.0f, 145.0f,
        12.0f);

    g.setColour(juce::Colour(0xffbd286b));
    g.setFont(juce::Font(16.0f, juce::Font::bold));
    g.drawText(
        "EDIT NOTES",
        60, 365, 200, 25,
        juce::Justification::left);

    g.setFont(juce::Font(14.0f));
    g.drawText(
        "DIRTYMONEY AUTOTUNE",
        40, 610, 350, 25,
        juce::Justification::left);
}

void DirtyMoneyAutoTuneAudioProcessorEditor::resized()
{
    logoLabel.setBounds(35, 25, 260, 45);

    keySelector.setBounds(35, 75, 135, 30);
    scaleSelector.setBounds(180, 75, 145, 30);
    rangeSelector.setBounds(355, 75, 180, 30);

    presetLabel.setBounds(720, 25, 250, 45);

    keyLabel.setBounds(180, 190, 350, 140);
    scaleLabel.setBounds(180, 330, 250, 35);

    autoKeyButton.setBounds(55, 155, 180, 35);

    retuneLabel.setBounds(735, 145, 250, 30);
    retuneKnob.setBounds(765, 180, 200, 190);

    humanizeLabel.setBounds(730, 390, 140, 30);
    humanizeKnob.setBounds(730, 420, 125, 135);

    flexLabel.setBounds(880, 390, 130, 30);
    flexKnob.setBounds(875, 420, 125, 135);

    modernButton.setBounds(740, 565, 115, 30);
    classicButton.setBounds(870, 565, 115, 30);
}
