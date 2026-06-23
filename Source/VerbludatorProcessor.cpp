#include "VerbludatorProcessor.h"
#include "VerbludatorEditor.h"

//==============================================================================
void VerbludatorDSPChannel::prepare(double sr)
{
    sampleRate = sr;

    *hpfInput.coefficients = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, 10.0);
    *lowCut.coefficients = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 80.0, 0.8f, 0.35f);

    float defaultCutoff = 2000.0f + tone * 6000.0f;
    *lpfTone.coefficients = *juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, defaultCutoff);

    *midCutDeep.coefficients = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 600.0, 0.8f, 0.3f);

    *hpfOutput.coefficients = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, 20.0);
}

void VerbludatorDSPChannel::reset()
{
    hpfInput.reset();
    lowCut.reset();
    lpfTone.reset();
    midCutDeep.reset();
    hpfOutput.reset();
}

float VerbludatorDSPChannel::processSample(float input)
{
    float x = input;

    // STAGE 1 — Input buffer + fuzz amplifier
    x = hpfInput.processSample(x);
    x = lowCut.processSample(x);
    x *= (1.0f + drive * 20.0f);

    // FUZZ STAGE 1 — Hard clip (transistor feel)
    x = hardClip(x, 0.7f);
    x *= 0.6f;

    // FUZZ STAGE 2 — Second fuzz cascade (aggressive feedback)
    float feedbackGain = deepMode ? 0.7f : 0.5f;
    float feedback = x * drive * feedbackGain;
    x += feedback;
    x = hardClip(x, 0.8f);
    x *= 0.5f;

    // DEEP MODE — Mid cut + extra compression
    if (deepMode)
    {
        x = midCutDeep.processSample(x);
        x = softCompress(x, 0.6f);
    }

    // TONE STAGE — Parametric LPF (800Hz to 12kHz)
    float lpfCutoff = 800.0f + tone * 11200.0f;
    *lpfTone.coefficients = *juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, lpfCutoff);
    x = lpfTone.processSample(x);

    // OUTPUT STAGE — DC block + level compensation
    x = hpfOutput.processSample(x);
    float levelComp = 0.7f / (0.5f + drive * 0.5f);
    x *= levelComp;

    return saturate(x);
}

//==============================================================================
VerbludatorAudioProcessor::VerbludatorAudioProcessor()
    : AudioProcessor (BusesProperties()
          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    driveParam = new juce::AudioParameterFloat(
        juce::ParameterID("drive", 1), "Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f);
    addParameter(driveParam);

    toneParam = new juce::AudioParameterFloat(
        juce::ParameterID("tone", 1), "Tone",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f);
    addParameter(toneParam);

    deepModeParam = new juce::AudioParameterBool(
        juce::ParameterID("deepmode", 1), "Deep Mode", false);
    addParameter(deepModeParam);
}

VerbludatorAudioProcessor::~VerbludatorAudioProcessor() {}

//==============================================================================
const juce::String VerbludatorAudioProcessor::getName() const { return JucePlugin_Name; }
bool VerbludatorAudioProcessor::acceptsMidi() const { return false; }
bool VerbludatorAudioProcessor::producesMidi() const { return false; }
bool VerbludatorAudioProcessor::isMidiEffect() const { return false; }
double VerbludatorAudioProcessor::getTailLengthSeconds() const { return 0.0; }
int VerbludatorAudioProcessor::getNumPrograms() { return 1; }
int VerbludatorAudioProcessor::getCurrentProgram() { return 0; }
void VerbludatorAudioProcessor::setCurrentProgram(int) {}
const juce::String VerbludatorAudioProcessor::getProgramName(int) { return {}; }
void VerbludatorAudioProcessor::changeProgramName(int, const juce::String&) {}

bool VerbludatorAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* VerbludatorAudioProcessor::createEditor()
{
    return new VerbludatorAudioProcessorEditor(*this);
}

bool VerbludatorAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet();
}

//==============================================================================
void VerbludatorAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    dspL.prepare(sampleRate);
    dspR.prepare(sampleRate);
    dspL.reset();
    dspR.reset();
}

void VerbludatorAudioProcessor::releaseResources() {}

void VerbludatorAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    float drive = driveParam->get();
    float tone = toneParam->get();
    bool deep = deepModeParam->get();

    dspL.setDrive(drive);
    dspR.setDrive(drive);
    dspL.setTone(tone);
    dspR.setTone(tone);
    dspL.setDeepMode(deep);
    dspR.setDeepMode(deep);

    auto numSamples = buffer.getNumSamples();
    auto* chL = buffer.getWritePointer(0);
    auto* chR = buffer.getWritePointer(1);

    for (int i = 0; i < numSamples; ++i)
    {
        chL[i] = dspL.processSample(chL[i]);
        chR[i] = dspR.processSample(chR[i]);
    }
}

//==============================================================================
void VerbludatorAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, true);
    stream.writeFloat(driveParam->get());
    stream.writeFloat(toneParam->get());
    stream.writeInt(deepModeParam->get() ? 1 : 0);
}

void VerbludatorAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::MemoryInputStream stream(data, static_cast<size_t>(sizeInBytes), false);
    driveParam->setValueNotifyingHost(driveParam->convertTo0to1(stream.readFloat()));
    toneParam->setValueNotifyingHost(toneParam->convertTo0to1(stream.readFloat()));
    deepModeParam->setValueNotifyingHost(stream.readInt() != 0);
}
