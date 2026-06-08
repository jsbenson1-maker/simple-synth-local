#include "SimpleSynthComponent.h"

SimpleSynthComponent::SimpleSynthComponent(SimpleSynthProcessor& processor)
    : AudioProcessorComponent (&processor), processorRef(processor)
{
    // Create Frequency Slider
    frequencySlider = new juce::Slider ("Frequency");
    frequencySlider->setRange (220.0f, 880.0f);
    frequencySlider->setValue (440.0f);
    frequencySlider->addListener (this);

    addAndMakeVisible (frequencySlider);

    // Create Keyboard Buttons
    for (int i = 0; i < 12; ++i)
    {
        keyboardButtons[i] = new juce::Button();
        keyboardButtons[i]->setButtonText(juce::String::formatted("%d", i + 1));
        keyboardButtons[i]->addListener(this);
        addAndMakeVisible(keyboardButtons[i]);
    }
}

void SimpleSynthComponent::resized()
{
    // Position elements (example)
    frequencySlider->setBounds(10, 10, 150, 20);

    int buttonWidth = 50;
    int buttonHeight = 50;
    int x = 10;
    int y = 50;

    for(int i = 0; i < 12; ++i)
    {
        keyboardButtons[i]->setBounds(x, y, buttonWidth, buttonHeight);
        x += buttonWidth + 5;
    }
}

void SimpleSynthComponent::buttonClicked (juce::Button* button)
{
    if(button == keyboardButtons[0]){
        noteKeyPressed(0);
    }
    else if(button == keyboardButtons[1]){
        noteKeyPressed(1);
    }
    else if(button == keyboardButtons[2]){
        noteKeyPressed(2);
    }
    else if(button == keyboardButtons[3]){
        noteKeyPressed(3);
    }
    else if(button == keyboardButtons[4]){
        noteKeyPressed(4);
    }
    else if(button == keyboardButtons[5]){
        noteKeyPressed(5);
    }
    else if(button == keyboardButtons[6]){
        noteKeyPressed(6);
    }
    else if(button == keyboardButtons[7]){
        noteKeyPressed(7);
    }
    else if(button == keyboardButtons[8]){
        noteKeyPressed(8);
    }
    else if(button == keyboardButtons[9]){
        noteKeyPressed(9);
    }
    else if(button == keyboardButtons[10]){
        noteKeyPressed(10);
    }
    else if(button == keyboardButtons[11]){
        noteKeyPressed(11);
    }
}


void SimpleSynthComponent::noteKeyPressed(int note)
{
    // Calculate frequency from note number
    float frequency = 220.0f * std::pow(2.0f, (float)note / 12.0f);
    processorRef.setOscillatorFrequency(frequency);
    processorRef.noteOn();
}

void SimpleSynthComponent::sliderValueChanged (juce::Slider* slider)
{
    if (slider == frequencySlider)
    {
        processorRef.setOscillatorFrequency((float)frequencySlider->getValue());
    }
}