#pragma once
#include <JuceHeader.h>
#include <functional>

class Sequencer : public juce::Timer
{
public:
    std::function<void(int column)> onTick;

    void setBPM(double bpm)
    {
        currentBPM = bpm;
        if (isTimerRunning())
            startTimer(intervalMs());
    }

    void start()
    {
        currentColumn = -1;
        startTimer(intervalMs());
    }

    void stop()  { stopTimer(); }

    int getCurrentColumn() const { return currentColumn; }

private:
    void timerCallback() override
    {
        currentColumn = (currentColumn + 1) % 16;
        if (onTick) onTick(currentColumn);
    }

    int intervalMs() const
    {
        return juce::roundToInt(60000.0 / (currentBPM * 4.0));
    }

    double currentBPM    = 120.0;
    int    currentColumn = -1;
};
