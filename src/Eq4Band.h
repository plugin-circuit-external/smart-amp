/*
  ==============================================================================

  Eq4Band

  Splits the signal at 200, 2000 and 5000 Hz with one-pole filters and adds
  the four bands again, each with its own gain.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"


//==============================================================================

class Eq4Band
{
public:
    void process (const float* inData, float* outData, MidiBuffer& midiMessages, const int numSamples, const int numInputChannels, const int sampleRate);

    /** In decibels. Cheap when nothing has changed. */
    void setParameters(float bass_slider, float mid_slider, float treble_slider, float presence_slider);

    void reset() { split200.state = split2000.state = split5000.state = 0.0f; }

private:
    struct OnePole
    {
        float process(float input);
        void setCutoff(double frequency, int sampleRate);

        float decay = 0.0f, gain = 1.0f, state = 0.0f;
    };

    void setSampleRate(int newSampleRate);

    int currentSampleRate = 0;
    OnePole split200, split2000, split5000;
    float decibels[4] = { 0.0f, 0.0f, 0.0f, 0.0f }; // bass, mid, treble, presence
    float gains[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
};
