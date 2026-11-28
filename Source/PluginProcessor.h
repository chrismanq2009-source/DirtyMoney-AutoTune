
#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>

class DirtyMoneyAutoTuneAudioProcessor : public juce::AudioProcessor
{
public:
    DirtyMoneyAutoTuneAudioProcessor();
    ~DirtyMoneyAutoTuneAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    void processBlock(
        juce::AudioBuffer<float>& buffer,
        juce::MidiBuffer& midiMessages) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;

    std::atomic<float> detectedPitch { 0.0f };
    std::atomic<float> targetPitch { 0.0f };

    juce::String detectedNote = "--";

private:
    double currentSampleRate = 44100.0;

    float smoothedPitch = 0.0f;
    float phase = 0.0f;
static constexpr int delayBufferSize = 16384;

std::array<std::array<float, delayBufferSize>, 2> pitchDelayBuffer{};

int delayWritePosition = 0;

float correctionRatio = 1.0f;
float stableMidiNote = -1.0f;

int noteHoldCounter = 0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DirtyMoneyAutoTuneAudioProcessor)
};
