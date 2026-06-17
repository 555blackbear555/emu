#pragma once
#include <JuceHeader.h>
#include <functional>

class ToneMatrixGrid : public juce::Component
{
public:
    std::function<void(int row, int col, bool active)> onCellToggled;

    ToneMatrixGrid() { memset(grid, 0, sizeof(grid)); }

    void setCurrentColumn(int col)
    {
        currentColumn = col;
        repaint();
    }

    bool isCellActive(int row, int col) const { return grid[row][col]; }

    void clearAll()
    {
        memset(grid, 0, sizeof(grid));
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colours::black);

        float cellW = getWidth()  / 16.0f;
        float cellH = getHeight() / 16.0f;
        const float gap = 2.0f;

        for (int row = 0; row < 16; ++row)
        {
            for (int col = 0; col < 16; ++col)
            {
                juce::Rectangle<float> cell(
                    col * cellW + gap,
                    row * cellH + gap,
                    cellW - gap * 2.0f,
                    cellH - gap * 2.0f);

                bool active  = grid[row][col];
                bool playing = (col == currentColumn);

                juce::Colour c;
                if (active && playing)
                    c = juce::Colours::white;
                else if (active)
                    c = juce::Colour(0xff00e5b4);
                else if (playing)
                    c = juce::Colour(0xff1a3a3a);
                else
                    c = juce::Colour(0xff0d2020);

                g.setColour(c);
                g.fillRoundedRectangle(cell, 3.0f);
            }
        }
    }

    void mouseDown(const juce::MouseEvent& e) override
    {
        auto [row, col] = cellAt(e.x, e.y);
        if (row < 0) return;
        dragValue = !grid[row][col];
        setCell(row, col, dragValue);
        lastCell = {row, col};
    }

    void mouseDrag(const juce::MouseEvent& e) override
    {
        auto [row, col] = cellAt(e.x, e.y);
        if (row < 0 || (row == lastCell.first && col == lastCell.second)) return;
        lastCell = {row, col};
        setCell(row, col, dragValue);
    }

private:
    std::pair<int, int> cellAt(int x, int y) const
    {
        int col = static_cast<int>(x / (getWidth()  / 16.0f));
        int row = static_cast<int>(y / (getHeight() / 16.0f));
        if (col < 0 || col >= 16 || row < 0 || row >= 16)
            return {-1, -1};
        return {row, col};
    }

    void setCell(int row, int col, bool value)
    {
        grid[row][col] = value;
        repaint();
        if (onCellToggled) onCellToggled(row, col, value);
    }

    bool               grid[16][16];
    int                currentColumn = -1;
    bool               dragValue     = true;
    std::pair<int,int> lastCell      = {-1, -1};
};
