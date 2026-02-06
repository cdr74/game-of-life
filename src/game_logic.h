#pragma once

#include <vector>
#include <cstdint>

class GameLogic {
public:
    struct Parameters {
        float activePercentage = 30.0f;
        float generationsPerSecond = 10.0f;
        bool paused = false;
        int gridSize = 1000;
    };

    void initialize(float activePercentage, int gridSize = 1000);
    void update(double dt);
    void reset(float activePercentage);
    void resize(int newSize);
    void togglePause();

    const uint8_t* getCellData() const;
    int getGeneration() const;
    int getPopulation() const;
    bool isPaused() const;
    int getGridWidth() const { return gridWidth_; }
    int getGridHeight() const { return gridHeight_; }
    int getGridSize() const { return gridSize_; }
    Parameters& getParameters();

private:
    std::vector<uint8_t> currentGrid_;
    std::vector<uint8_t> nextGrid_;
    Parameters params_;
    int gridWidth_ = 1000;
    int gridHeight_ = 1000;
    int gridSize_ = 1000000;
    int generation_ = 0;
    int population_ = 0;
    double accumulator_ = 0.0;

    void computeNextGeneration();
    int countNeighbors(int x, int y) const;
    int wrapX(int x) const { return (x + gridWidth_) % gridWidth_; }
    int wrapY(int y) const { return (y + gridHeight_) % gridHeight_; }
};
