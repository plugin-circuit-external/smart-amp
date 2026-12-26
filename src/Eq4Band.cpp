/*
  ==============================================================================

  Eq4Band

  ==============================================================================
*/

#include "Eq4Band.h"

float Eq4Band::OnePole::process(float input)
{
    // The constant keeps the filter out of the denormal range in silence
    state = gain * input + decay * state + 1.0e-29f;
    return state;
}

void Eq4Band::OnePole::setCutoff(double frequency, int sampleRate)
{
    const float pi = 3.1415926f;
    decay = (float) std::exp(-2.0 * pi * frequency / sampleRate);
    gain = (float) (1.0 - decay);
}

void Eq4Band::setSampleRate(int newSampleRate)
{
    currentSampleRate = newSampleRate;
    split200.setCutoff(200.0, newSampleRate);
    split2000.setCutoff(2000.0, newSampleRate);
    split5000.setCutoff(5000.0, newSampleRate);
}

void Eq4Band::setParameters(float bass_slider, float mid_slider, float treble_slider, float presence_slider)
{
    const float newDecibels[4] = { bass_slider, mid_slider, treble_slider, presence_slider };
    const float decibelsPerNeper = 8.65617025f; // what this equaliser has always used, 20 / ln(10) is 8.6859

    for (int band = 0; band < 4; ++band)
    {
        if (newDecibels[band] != decibels[band])
        {
            decibels[band] = newDecibels[band];
            gains[band] = std::exp(newDecibels[band] / decibelsPerNeper);
        }
    }
}

void Eq4Band::process (const float* inData, float* outData,
                       MidiBuffer& /*midiMessages*/,
                       const int numSamples,
                       const int /*numInputChannels*/,
                       const int sampleRate)
{
    if (sampleRate != currentSampleRate)
        setSampleRate(sampleRate);

    for (int i = 0; i < numSamples; ++i)
    {
        const float input = inData[i];
        const float below2000 = split2000.process(input);
        const float above2000 = input - below2000;
        const float bass = split200.process(below2000);
        const float treble = split5000.process(above2000);

        outData[i] = bass * gains[0]
                     + (below2000 - bass) * gains[1]
                     + treble * gains[2]
                     + (above2000 - treble) * gains[3];
    }
}
