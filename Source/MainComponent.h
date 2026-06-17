#pragma once
#include <JuceHeader.h>
#include "ToneMatrixGrid.h"
#include "Sequencer.h"
#include "SineWaveVoice.h"

class MainComponent : public juce::AudioAppComponent
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void onSequencerTick(int col);

    ToneMatrixGrid    grid;
    Sequencer         sequencer;
    juce::Synthesiser synth;

    juce::TextButton playButton { "Play" };
    juce::Slider     bpmSlider;
    juce::Label      bpmLabel;

    static constexpr int MIDI_CHANNEL = 1;
    static constexpr int NUM_VOICES   = 16;
    static const     int PENTATONIC[16];

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
