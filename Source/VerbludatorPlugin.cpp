#include "VerbludatorProcessor.h"

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VerbludatorAudioProcessor();
}
