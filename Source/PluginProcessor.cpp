
#include "PluginProcessor.h"
#include "PluginEditor.h"

DirtyMoneyAutoTuneAudioProcessor::
DirtyMoneyAutoTuneAudioProcessor()
    : AudioProcessor(
        BusesProperties()
            .withInput("Input", juce::AudioChannelSet::stereo(), true)
            .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS",
      {
          std::make_unique<juce::AudioParameterFloat>(
              "retune", "Retune Speed",
              juce::NormalisableRange<float>(0.1f, 100.0f),
              30.0f),

          std::make_unique<juce::AudioParameterFloat>(
              "humanize", "Humanize",
              juce::NormalisableRange<float>(0.0f, 100.0f),
              10.0f),

          std::make_unique<juce::AudioParameterFloat>(
              "flex", "Flex Tune",
              juce::NormalisableRange<float>(0.0f, 100.0f),
              15.0f),

          std::make_unique<juce::AudioParameterFloat>(
              "mix", "Mix",
              juce::NormalisableRange<float>(0.0f, 100.0f),
              100.0f)
      })
{
}

void DirtyMoneyAutoTuneAudioProcessor::prepareToPlay(
    double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    currentSampleRate = sampleRate;
    smoothedPitch = 0.0f;
    phase = 0.0f;
}

void DirtyMoneyAutoTuneAudioProcessor::releaseResources()
{
}

void DirtyMoneyAutoTuneAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    auto* retune = parameters.getRawParameterValue("retune");
    auto* mix = parameters.getRawParameterValue("mix");

    const float retuneSpeed = retune->load();
    const float wet = mix->load() / 100.0f;

    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();

    if (channels == 0)
        return;

    const float* input = buffer.getReadPointer(0);

    float frequency = 0.0f;
    float crossingCount = 0.0f;

    for (int i = 1; i < samples; ++i)
    {
        if (input[i - 1] <= 0.0f && input[i] > 0.0f)
            crossingCount += 1.0f;
    }

    if (crossingCount > 0.0f)
        frequency = crossingCount * (float)currentSampleRate
                    / (float)samples;

    if (frequency > 65.0f && frequency < 1100.0f)
    {
        const float midiNote =
            69.0f + 12.0f * std::log2(frequency / 440.0f);

        detectedPitch.store(midiNote);

        const int note = juce::roundToInt(midiNote);

        static const char* names[] = {
            "C", "C#", "D", "D#", "E", "F",
            "F#", "G", "G#", "A", "A#", "B"
        };

        detectedNote = names[(note % 12 + 12) % 12];

        const float target = (float)note;

        const float smoothing =
            juce::jlimit(0.001f, 0.5f,
                        retuneSpeed / 100.0f);

        smoothedPitch += (target - smoothedPitch) * smoothing;
        targetPitch.store(smoothedPitch);
    }

    juce::ignoreUnused(wet, channels);
}

juce::AudioProcessorEditor*
DirtyMoneyAutoTuneAudioProcessor::createEditor()
{
    return new DirtyMoneyAutoTuneAudioProcessorEditor(*this);
}

bool DirtyMoneyAutoTuneAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String DirtyMoneyAutoTuneAudioProcessor::getName() const
{
    return "DirtyMoney AutoTune";
}

bool DirtyMoneyAutoTuneAudioProcessor::acceptsMidi() const
{
    return true;
}

bool DirtyMoneyAutoTuneAudioProcessor::producesMidi() const
{
    return false;
}

bool DirtyMoneyAutoTuneAudioProcessor::isMidiEffect() const
{
    return false;
}

double DirtyMoneyAutoTuneAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DirtyMoneyAutoTuneAudioProcessor::getNumPrograms()
{
    return 1;
}

int DirtyMoneyAutoTuneAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DirtyMoneyAutoTuneAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String
DirtyMoneyAutoTuneAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void DirtyMoneyAutoTuneAudioProcessor::changeProgramName(
    int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void DirtyMoneyAutoTuneAudioProcessor::getStateInformation(
    juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void DirtyMoneyAutoTuneAudioProcessor::setStateInformation(
    const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(
        getXmlFromBinary(data, sizeInBytes));

    if (xml != nullptr)
        parameters.replaceState(
            juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DirtyMoneyAutoTuneAudioProcessor();
}
