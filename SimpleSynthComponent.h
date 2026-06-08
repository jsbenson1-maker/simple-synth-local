#pragma once

#include <JuceHeader.h>
#include "SimpleSynthProcessor.h"

class SimpleSynthComponent  : public juce::AudioProcessorComponent
{
public:
    SimpleSynthComponent(SimpleSynthProcessor& processor) : AudioProcessorComponent (&processor), processorRef(processor)
    {
        setSize (800, 600);
    }

    ~SimpleSynthComponent() override {}

    void paint (juce::Graphics& g) override
    {
        // (Optional) Background color, etc.
    }

    void resized() override
    {
        // Position GUI elements
    }

private:
    SimpleSynthProcessor& processorRef;

    // GUI elements
    juce::Slider* frequencySlider;
    juce::Button keyboardButtons[12];

    void noteKeyPressed(int note);
};