#pragma once
#include <JuceHeader.h>

struct SineWaveSound : public juce::SynthesiserSound
{
    bool appliesToNote(int) override    { return true; }
    bool appliesToChannel(int) override { return true; }
};

class SineWaveVoice : public juce::SynthesiserVoice
{
public:
    bool canPlaySound(juce::SynthesiserSound* s) override
    {
        return dynamic_cast<SineWaveSound*>(s) != nullptr;
    }

    void startNote(int midiNote, float velocity, juce::SynthesiserSound*, int) override
    {
        double freq = juce::MidiMessage::getMidiNoteInHertz(midiNote);
        phaseDelta  = freq / getSampleRate() * juce::MathConstants<double>::twoPi;
        phase       = 0.0;
        level       = velocity * 0.4f;

        adsr.setSampleRate(getSampleRate());
        juce::ADSR::Parameters p;
        p.attack  = 0.005f;
        p.decay   = 0.30f;
        p.sustain = 0.0f;
        p.release = 0.05f;
        adsr.setParameters(p);
        adsr.noteOn();
    }

    void stopNote(float, bool allowTailOff) override
    {
        if (allowTailOff)
            adsr.noteOff();
        else
        {
            adsr.reset();
            clearCurrentNote();
        }
    }

    using juce::SynthesiserVoice::renderNextBlock;

    void renderNextBlock(juce::AudioBuffer<float>& buffer,
                         int startSample, int numSamples) override
    {
        if (!adsr.isActive())
        {
            clearCurrentNote();
            return;
        }

        for (int i = startSample; i < startSample + numSamples; ++i)
        {
            float env    = adsr.getNextSample();
            float sample = static_cast<float>(std::sin(phase)) * level * env;

            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.addSample(ch, i, sample);

            phase = std::fmod(phase + phaseDelta,
                              juce::MathConstants<double>::twoPi);
        }

        if (!adsr.isActive())
            clearCurrentNote();
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

private:
    double     phase      = 0.0;
    double     phaseDelta = 0.0;
    float      level      = 0.4f;
    juce::ADSR adsr;
};
