#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class VerbludatorDSPChannel
{
public:
    void prepare(double sampleRate);
    void reset();
    float processSample(float input);

    void setDrive(float v) { drive = v; }
    void setTone(float v) { tone = v; }
    void setDeepMode(bool v) { deepMode = v; }

private:
    float drive = 0.5f;
    float tone = 0.5f;
    bool deepMode = false;
    double sampleRate = 44100.0;

    juce::dsp::IIR::Filter<float> hpfInput;
    juce::dsp::IIR::Filter<float> lowCut;
    juce::dsp::IIR::Filter<float> lpfTone;
    juce::dsp::IIR::Filter<float> midCutDeep;
    juce::dsp::IIR::Filter<float> hpfOutput;

    static inline float hardClip(float x, float threshold)
    {
        if (x > threshold) return threshold;
        if (x < -threshold) return -threshold;
        return x;
    }

    static inline float softCompress(float x, float ratio)
    {
        float absX = std::abs(x);
        if (absX > 0.3f)
            return x * (0.3f / absX) * (1.0f - ratio) + x * ratio;
        return x;
    }

    static inline float saturate(float x)
    {
        if (x > 0.95f) return 0.95f;
        if (x < -0.95f) return -0.95f;
        return x;
    }
};

//==============================================================================
class VerbludatorAudioProcessor : public juce::AudioProcessor
{
public:
    VerbludatorAudioProcessor();
    ~VerbludatorAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioParameterFloat* driveParam;
    juce::AudioParameterFloat* toneParam;
    juce::AudioParameterBool* deepModeParam;

private:
    VerbludatorDSPChannel dspL, dspR;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VerbludatorAudioProcessor)
};
