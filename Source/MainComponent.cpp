#include "MainComponent.h"

// C pentatonic major: C4–C7 (16 pitches, row 0 = highest)
const int MainComponent::PENTATONIC[16] = {
    60, 62, 64, 67, 69,   // C4 D4 E4 G4 A4
    72, 74, 76, 79, 81,   // C5 D5 E5 G5 A5
    84, 86, 88, 91, 93,   // C6 D6 E6 G6 A6
    96                     // C7
};

MainComponent::MainComponent()
{
    synth.addSound(new SineWaveSound());
    for (int i = 0; i < NUM_VOICES; ++i)
        synth.addVoice(new SineWaveVoice());

    addAndMakeVisible(grid);

    playButton.setClickingTogglesState(true);
    playButton.setColour(juce::TextButton::buttonColourId,    juce::Colour(0xff0d2020));
    playButton.setColour(juce::TextButton::buttonOnColourId,  juce::Colour(0xff1a6b6b));
    playButton.setColour(juce::TextButton::textColourOffId,   juce::Colour(0xff00e5b4));
    playButton.setColour(juce::TextButton::textColourOnId,    juce::Colours::white);
    playButton.onClick = [this]
    {
        if (playButton.getToggleState())
        {
            playButton.setButtonText("Stop");
            sequencer.start();
        }
        else
        {
            playButton.setButtonText("Play");
            sequencer.stop();
            grid.setCurrentColumn(-1);
        }
    };
    addAndMakeVisible(playButton);

    bpmLabel.setText("BPM", juce::dontSendNotification);
    bpmLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00e5b4));
    bpmLabel.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(bpmLabel);

    bpmSlider.setRange(60.0, 180.0, 1.0);
    bpmSlider.setValue(120.0);
    bpmSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    bpmSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 24);
    bpmSlider.setColour(juce::Slider::textBoxTextColourId,       juce::Colours::white);
    bpmSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff0d2020));
    bpmSlider.setColour(juce::Slider::textBoxOutlineColourId,    juce::Colours::transparentBlack);
    bpmSlider.setColour(juce::Slider::thumbColourId,             juce::Colour(0xff00e5b4));
    bpmSlider.setColour(juce::Slider::trackColourId,             juce::Colour(0xff1a6b6b));
    bpmSlider.onValueChange = [this] { sequencer.setBPM(bpmSlider.getValue()); };
    addAndMakeVisible(bpmSlider);

    sequencer.onTick = [this](int col) { onSequencerTick(col); };
    sequencer.setBPM(120.0);

    setSize(560, 620);
    setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
    sequencer.stop();
    shutdownAudio();
}

void MainComponent::prepareToPlay(int, double sampleRate)
{
    synth.setCurrentPlaybackSampleRate(sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    bufferToFill.clearActiveBufferRegion();
    juce::MidiBuffer emptyMidi;
    synth.renderNextBlock(*bufferToFill.buffer, emptyMidi,
                          bufferToFill.startSample, bufferToFill.numSamples);
}

void MainComponent::releaseResources() {}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(8);
    int  side = juce::jmin(area.getWidth(), area.getHeight() - 52);
    grid.setBounds(area.removeFromTop(side));
    area.removeFromTop(8);

    bpmLabel.setBounds(area.removeFromLeft(44));
    playButton.setBounds(area.removeFromRight(80));
    area.removeFromRight(8);
    bpmSlider.setBounds(area);
}

void MainComponent::onSequencerTick(int col)
{
    grid.setCurrentColumn(col);
    for (int row = 0; row < 16; ++row)
    {
        if (grid.isCellActive(row, col))
        {
            int midiNote = PENTATONIC[15 - row]; // row 0 = top of grid = highest pitch
            synth.noteOn(MIDI_CHANNEL, midiNote, 0.8f);
        }
    }
}
