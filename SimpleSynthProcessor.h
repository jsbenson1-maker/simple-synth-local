#pragma once

#include <JuceHeader.h>

class SimpleSynthProcessor  : public juce::AudioProcessor
{
public:
    SimpleSynthProcessor() : AudioProcessor (BusesProperties().withInput  ("Input",  juce::AudioChannelSet::mono, true)
                                             .withOutput ("Output", juce::AudioChannelSet::stereo, true))
    {
    }

    ~SimpleSynthProcessor() override {}

    void prepareToPlay (double sampleRate, int samplesPerBlockExpected) override
    {
        // Calculate ADSR times in samples
        attackTime = 0.1 * sampleRate;
        decayTime = 0.2 * sampleRate;
        sustainLevel = 0.7;
        releaseTime = 0.3 * sampleRate;

        // Initialize oscillator frequency
        oscFrequency = 440.0f;
    }

    void getNextAudioBlock (const juce::AudioBuffer<float>& buffer, const juce::AudioBuffer<float>& secondaryBuffer) override
    {
        // Get pointers to audio data
        float* leftChannel = buffer.getWritePointer (0);
        float* rightChannel = buffer.getWritePointer (1);

        // Process each sample
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            // Calculate oscillator value
            float oscillatorValue = (float)std::sin (2.0f * juce::MathConstants<double>::pi * oscFrequency * (double)sample / getSampleRate());

            // Apply ADSR envelope
            float envelopeValue = adsr.calculateNextValue(sample);

            // Apply to channels
            leftChannel[sample] = oscillatorValue * envelopeValue;
            rightChannel[sample] = oscillatorValue * envelopeValue;
        }
    }

    void reset() override
    {
        // Reset ADSR envelope
        adsr.reset();
    }

    void noteOn()
    {
        adsr.triggerOn();
    }

    void noteOff()
    {
        adsr.triggerOff();
    }

    void setOscillatorFrequency(float frequency)
    {
        oscFrequency = frequency;
    }

private:
    // ADSR envelope generator
    struct ADSR
    {
        void triggerOn() { state = 1; }
        void triggerOff() { state = 3; }
        float calculateNextValue(int sample)
        {
            float value = 0.0f;

            switch (state)
            {
            case 1: // Attack
                if (sample < attackTime)
                    value = (float)sample / attackTime;
                else
                {
                    state = 2;
                    value = 1.0f;
                }
                break;
            case 2: // Decay
                if (sample < attackTime + decayTime)
                {
                    value = 1.0f - ((float)sample - attackTime) / decayTime * (1.0f - sustainLevel);
                }
                else
                {
                    state = 3;
                    value = sustainLevel;
                }
                break;
            case 3: // Sustain
                value = sustainLevel;
                break;
            case 4: // Release
                if (sample < attackTime + decayTime + releaseTime)
                {
                    value = sustainLevel * (1.0f - ((float)sample - attackTime - decayTime) / releaseTime);
                }
                else
                {
                    value = 0.0f;
                    state = 0; //idle
                }
                break;
            default:
                break;
            }
            return value;
        }

        void reset() { state = 0; }

    private:
        int state = 0; // 0=idle, 1=attack, 2=decay, 3=sustain, 4=release
        int attackTime;
        int decayTime;
        int releaseTime;
        float sustainLevel;
    };

    ADSR adsr;
    float oscFrequency;
    int attackTime;
    int decayTime;
    int releaseTime;
    float sustainLevel;
};