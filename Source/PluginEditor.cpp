
#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xfffff8fb };
    const juce::Colour panel { 0xffffffff };
    const juce::Colour palePink { 0xffffeaf2 };
    const juce::Colour pink { 0xffed4f91 };
    const juce::Colour hotPink { 0xffd52c79 };
    const juce::Colour dark { 0xff54243c };
    const juce::Colour muted { 0xffa47b90 };

    class PinkLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        void drawRotarySlider(
            juce::Graphics& g,
            int x, int y, int width, int height,
            float sliderPos,
            float startAngle,
            float endAngle,
            juce::Slider&) override
        {
            auto radius = juce::jmin(width, height) * 0.36f;
            auto centreX = x + width * 0.5f;
            auto centreY = y + height * 0.43f;

            auto angle = startAngle +
                sliderPos * (endAngle - startAngle);

            g.setColour(palePink);
            g.fillEllipse(
                centreX - radius - 9,
                centreY - radius - 9,
                (radius + 9) * 2,
                (radius + 9) * 2);

            juce::Path backgroundArc;
            backgroundArc.addCentredArc(
                centreX, centreY,
                radius + 5, radius + 5,
                0.0f, startAngle, endAngle, true);

            g.setColour(juce::Colour(0xffffd5e5));
            g.strokePath(
                backgroundArc,
                juce::PathStrokeType(6.0f));

            juce::Path valueArc;
            valueArc.addCentredArc(
                centreX, centreY,
                radius + 5, radius + 5,
                0.0f, startAngle, angle, true);

            g.setColour(pink);
            g.strokePath(
                valueArc,
                juce::PathStrokeType(
                    7.0f,
                    juce::PathStrokeType::curved,
                    juce::PathStrokeType::rounded));

            g.setColour(juce::Colours::white);
            g.fillEllipse(
                centreX - radius * 0.78f,
                centreY - radius * 0.78f,
                radius * 1.56f,
                radius * 1.56f);

            g.setColour(juce::Colour(0xffffc1d9));
            g.drawEllipse(
                centreX - radius * 0.78f,
                centreY - radius * 0.78f,
                radius * 1.56f,
                radius * 1.56f, 2.0f);

            auto pointerLength = radius * 0.65f;

            juce::Path pointer;
            pointer.addRoundedRectangle(
                -2.5f, -pointerLength,
                5.0f, pointerLength * 0.55f,
                2.5f);

            g.setColour(hotPink);
            g.fillPath(
                pointer,
                juce::AffineTransform::rotation(angle)
                    .translated(centreX, centreY));
        }
    };

    PinkLookAndFeel pinkLook;
}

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
            juce::Label::textColourId, dark);
    };

    setupLabel(logoLabel, "DirtyMoney", 30);
    setupLabel(keyLabel, "C", 100);
    setupLabel(scaleLabel, "MAJOR", 17);
    setupLabel(presetLabel, "POP VOCAL", 20);
    setupLabel(retuneLabel, "RETUNE SPEED", 16);
    setupLabel(humanizeLabel, "HUMANIZE", 15);
    setupLabel(flexLabel, "FLEX TUNE", 15);

    for (auto* label : {
        &logoLabel, &keyLabel, &scaleLabel,
        &presetLabel, &retuneLabel,
        &humanizeLabel, &flexLabel
    })
    {
        addAndMakeVisible(label);
    }

    keyLabel.setJustificationType(
        juce::Justification::centred);

    scaleLabel.setJustificationType(
        juce::Justification::centred);

    auto setupKnob = [](juce::Slider& slider,
                        float minimum,
                        float maximum,
                        float initial)
    {
        slider.setLookAndFeel(&pinkLook);

        slider.setSliderStyle(
            juce::Slider::RotaryHorizontalVerticalDrag);

        slider.setTextBoxStyle(
            juce::Slider::TextBoxBelow,
            false, 65, 24);

        slider.setRange(minimum, maximum, 0.1);
        slider.setValue(initial);

        slider.setColour(
            juce::Slider::textBoxTextColourId, dark);

        slider.setColour(
            juce::Slider::textBoxBackgroundColourId,
            juce::Colours::white);

        slider.setColour(
            juce::Slider::textBoxOutlineColourId,
            juce::Colour(0xffffd5e5));
    };

    setupKnob(retuneKnob, 0.1f, 100.0f, 30.0f);
    setupKnob(humanizeKnob, 0.0f, 100.0f, 10.0f);
    setupKnob(flexKnob, 0.0f, 100.0f, 15.0f);

    addAndMakeVisible(retuneKnob);
    addAndMakeVisible(humanizeKnob);
    addAndMakeVisible(flexKnob);

    retuneKnob.onValueChange = [this]
    {
        audioProcessor.parameters.getParameter("retune")
            ->setValueNotifyingHost(
                audioProcessor.parameters.getParameter("retune")
                    ->convertTo0to1(
                        (float)retuneKnob.getValue()));
    };

    humanizeKnob.onValueChange = [this]
    {
        audioProcessor.parameters.getParameter("humanize")
            ->setValueNotifyingHost(
                audioProcessor.parameters.getParameter("humanize")
                    ->convertTo0to1(
                        (float)humanizeKnob.getValue()));
    };

    flexKnob.onValueChange = [this]
    {
        audioProcessor.parameters.getParameter("flex")
            ->setValueNotifyingHost(
                audioProcessor.parameters.getParameter("flex")
                    ->convertTo0to1(
                        (float)flexKnob.getValue()));
    };

    rangeSelector.addItem("Soprano", 1);
    rangeSelector.addItem("Alto/Tenor", 2);
    rangeSelector.addItem("Baritone", 3);
    rangeSelector.addItem("Bass", 4);
    rangeSelector.setSelectedId(2);

    const char* notes[] = {
        "C", "C#", "D", "D#", "E", "F",
        "F#", "G", "G#", "A", "A#", "B"
    };

    for (int i = 0; i < 12; ++i)
        keySelector.addItem(notes[i], i + 1);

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
            juce::ComboBox::textColourId, dark);

        combo->setColour(
            juce::ComboBox::outlineColourId,
            juce::Colour(0xffffc5dc));

        combo->setColour(
            juce::ComboBox::arrowColourId, pink);

        addAndMakeVisible(combo);
    }

    autoKeyButton.setColour(
        juce::TextButton::buttonColourId, pink);

    autoKeyButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white);

    addAndMakeVisible(autoKeyButton);

    autoKeyButton.onClick = [this]
    {
        autoKeyButton.setButtonText(
            audioProcessor.detectedNote.isNotEmpty()
                ? "KEY: " + audioProcessor.detectedNote
                : "LISTENING...");
    };

    modernButton.setColour(
        juce::TextButton::buttonColourId, pink);

    classicButton.setColour(
        juce::TextButton::buttonColourId, hotPink);

    modernButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white);

    classicButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white);

    addAndMakeVisible(modernButton);
    addAndMakeVisible(classicButton);

    modernButton.onClick = [this]
    {
        modernButton.setColour(
            juce::TextButton::buttonColourId, pink);

        classicButton.setColour(
            juce::TextButton::buttonColourId, muted);

        repaint();
    };

    classicButton.onClick = [this]
    {
        classicButton.setColour(
            juce::TextButton::buttonColourId, hotPink);

        modernButton.setColour(
            juce::TextButton::buttonColourId, muted);

        repaint();
    };

    startTimerHz(15);
}

DirtyMoneyAutoTuneAudioProcessorEditor::
~DirtyMoneyAutoTuneAudioProcessorEditor()
{
    stopTimer();

    retuneKnob.setLookAndFeel(nullptr);
    humanizeKnob.setLookAndFeel(nullptr);
    flexKnob.setLookAndFeel(nullptr);
}

void DirtyMoneyAutoTuneAudioProcessorEditor::timerCallback()
{
    auto note = audioProcessor.detectedNote;

    if (note.isNotEmpty())
        keyLabel.setText(note, juce::dontSendNotification);

    repaint();
}

void DirtyMoneyAutoTuneAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    g.fillAll(background);

    g.setColour(panel);
    g.fillRoundedRectangle(
        bounds.reduced(12.0f), 18.0f);

    g.setColour(juce::Colour(0xffffc5dc));
    g.drawRoundedRectangle(
        bounds.reduced(12.0f), 18.0f, 2.0f);

    // Header
    g.setColour(dark);
    g.setFont(juce::Font(14.0f, juce::Font::bold));
    g.drawText("VOCAL RANGE", 350, 65, 160, 22,
               juce::Justification::left);

    g.drawText("KEY & SCALE", 35, 65, 160, 22,
               juce::Justification::left);

    // Main pitch panel
    g.setColour(palePink);
    g.fillRoundedRectangle(
        28.0f, 125.0f, 640.0f, 475.0f, 16.0f);

    // Pitch display
    g.setColour(juce::Colours::white);
    g.fillRoundedRectangle(
        45.0f, 230.0f, 605.0f, 120.0f, 14.0f);

    g.setColour(pink);
    g.drawRoundedRectangle(
        45.0f, 230.0f, 605.0f, 120.0f, 14.0f, 2.0f);

    g.setColour(dark);
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText("LIVE PITCH DETECTION",
        60, 205, 300, 20,
        juce::Justification::left);

    // Pitch correction meter
    g.setColour(juce::Colour(0xffffd5e5));
    g.fillRoundedRectangle(
        65.0f, 370.0f, 560.0f, 9.0f, 4.0f);

    g.setColour(pink);
    g.fillRoundedRectangle(
        280.0f, 370.0f, 130.0f, 9.0f, 4.0f);

    // Piano keyboard
    g.setColour(dark);
    g.setFont(juce::Font(15.0f, juce::Font::bold));
    g.drawText("EDIT NOTES",
        50, 400, 200, 24,
        juce::Justification::left);

    const int keyWidth = 72;
    const int keyHeight = 112;
    const int keyboardX = 45;
    const int keyboardY = 445;

    const char* pianoNotes[] = {
        "C", "D", "E", "F", "G", "A", "B"
    };

    for (int i = 0; i < 7; ++i)
    {
        int x = keyboardX + i * (keyWidth + 10);

        g.setColour(juce::Colours::white);
        g.fillRoundedRectangle(
            (float)x, (float)keyboardY,
            (float)keyWidth, (float)keyHeight, 9.0f);

        g.setColour(juce::Colour(0xffffc5dc));
        g.drawRoundedRectangle(
            (float)x, (float)keyboardY,
            (float)keyWidth, (float)keyHeight,
            9.0f, 1.5f);

        g.setColour(dark);
        g.setFont(juce::Font(14.0f));
        g.drawText(
            pianoNotes[i],
            x, keyboardY + 65,
            keyWidth, 25,
            juce::Justification::centred);
    }

    // Black keys
    const int blackPositions[] = { 0, 1, 3, 4, 5 };

    const char* blackNotes[] = {
        "C#", "D#", "F#", "G#", "A#"
    };

    for (int i = 0; i < 5; ++i)
    {
        int x = keyboardX +
            (blackPositions[i] + 1) * (keyWidth + 10) - 24;

        g.setColour(hotPink);
        g.fillRoundedRectangle(
            (float)x, (float)keyboardY,
            38.0f, 58.0f, 6.0f);

        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(10.0f));
        g.drawText(
            blackNotes[i],
            x, keyboardY + 25,
            38, 20,
            juce::Justification::centred);
    }

    // Right control panel
    g.setColour(palePink);
    g.fillRoundedRectangle(
        690.0f, 125.0f, 340.0f, 475.0f, 16.0f);

    g.setColour(dark);
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText("TUNING CONTROLS",
        720, 140, 250, 25,
        juce::Justification::centred);

    // Retune section
    g.setColour(juce::Colour(0xffffd5e5));
    g.drawLine(715.0f, 375.0f, 1005.0f, 375.0f, 1.0f);

    // Bottom branding
    g.setColour(hotPink);
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText(
        "DIRTYMONEY AUTOTUNE",
        35, 615, 300, 20,
        juce::Justification::left);

    g.setColour(muted);
    g.setFont(juce::Font(11.0f));
    g.drawText(
        "PINK EDITION  |  VST3",
        760, 615, 240, 20,
        juce::Justification::right);
}

void DirtyMoneyAutoTuneAudioProcessorEditor::resized()
{
    logoLabel.setBounds(35, 20, 280, 45);

    keySelector.setBounds(35, 88, 130, 30);
    scaleSelector.setBounds(175, 88, 155, 30);
    rangeSelector.setBounds(355, 88, 180, 30);

    presetLabel.setBounds(715, 30, 280, 35);

    autoKeyButton.setBounds(50, 155, 180, 36);

    keyLabel.setBounds(190, 230, 300, 110);
    scaleLabel.setBounds(190, 335, 300, 30);

    retuneLabel.setBounds(735, 175, 250, 25);
    retuneKnob.setBounds(755, 200, 220, 170);

    humanizeLabel.setBounds(725, 390, 135, 25);
    humanizeKnob.setBounds(720, 415, 140, 135);

    flexLabel.setBounds(875, 390, 135, 25);
    flexKnob.setBounds(870, 415, 140, 135);

    modernButton.setBounds(720, 565, 135, 30);
    classicButton.setBounds(870, 565, 135, 30);
}
