#include <JuceHeader.h>
#include "SimpleSynthProcessor.h"
#include "SimpleSynthComponent.h"

int main()
{
    // Create the audio processor
    SimpleSynthProcessor processor;

    // Create the audio component
    SimpleSynthComponent component(processor);

    // Set up the audio source and connect it to the processor
    std::unique_ptr<juce::AudioSource> source = std::make_unique<juce::AudioSource>();
    processor.setSource(source.get());

    // Set the component as the processor's editor
    processor.setEditor(&component);

    // Create the application and run it
    juce::AudioTransportManager transportManager;
    transportManager.addPlayer(&processor);
    transportManager.start();

    component.setVisible(true);
    return 0;
}