#include "game_logic.h"
#include <random>
#include <algorithm>

void GameLogic::initialize(float activePercentage, int gridSize) {
    gridWidth_ = gridSize;
    gridHeight_ = gridSize;
    gridSize_ = gridSize * gridSize;

    currentGrid_.resize(gridSize_, 0);
    nextGrid_.resize(gridSize_, 0);

    params_.activePercentage = activePercentage;
    params_.gridSize = gridSize;
    generation_ = 0;
    accumulator_ = 0.0;

    // Random initialization
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(0.0f, 100.0f);

    population_ = 0;
    for (int i = 0; i < gridSize_; ++i) {
        if (dis(gen) < activePercentage) {
            currentGrid_[i] = 1;  // Age 1 for newly born cells
            ++population_;
        }
    }
}

void GameLogic::update(double dt) {
    if (params_.paused) {
        return;
    }

    // Fixed timestep accumulator
    double timeStep = 1.0 / params_.generationsPerSecond;
    accumulator_ += dt;

    // Cap accumulator to prevent spiral of death
    if (accumulator_ > 0.2) {
        accumulator_ = 0.2;
    }

    while (accumulator_ >= timeStep) {
        computeNextGeneration();
        accumulator_ -= timeStep;
    }
}

void GameLogic::computeNextGeneration() {
    population_ = 0;

    for (int y = 0; y < gridHeight_; ++y) {
        for (int x = 0; x < gridWidth_; ++x) {
            int idx = y * gridWidth_ + x;
            int neighbors = countNeighbors(x, y);
            uint8_t currentAge = currentGrid_[idx];
            bool isAlive = currentAge > 0;

            // Conway's Rules
            if (isAlive) {
                if (neighbors == 2 || neighbors == 3) {
                    // Survive: increment age (cap at 255)
                    nextGrid_[idx] = std::min(255, currentAge + 1);
                    ++population_;
                } else {
                    // Die
                    nextGrid_[idx] = 0;
                }
            } else {
                if (neighbors == 3) {
                    // Born
                    nextGrid_[idx] = 1;
                    ++population_;
                } else {
                    // Stay dead
                    nextGrid_[idx] = 0;
                }
            }
        }
    }

    // Swap grids
    std::swap(currentGrid_, nextGrid_);
    ++generation_;
}

int GameLogic::countNeighbors(int x, int y) const {
    int count = 0;

    // Check all 8 neighbors with toroidal wraparound
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;  // Skip center cell

            int nx = wrapX(x + dx);
            int ny = wrapY(y + dy);
            int idx = ny * gridWidth_ + nx;

            if (currentGrid_[idx] > 0) {
                ++count;
            }
        }
    }

    return count;
}

void GameLogic::reset(float activePercentage) {
    initialize(activePercentage, params_.gridSize);
}

void GameLogic::resize(int newSize) {
    initialize(params_.activePercentage, newSize);
}

void GameLogic::togglePause() {
    params_.paused = !params_.paused;
}

const uint8_t* GameLogic::getCellData() const {
    return currentGrid_.data();
}

int GameLogic::getGeneration() const {
    return generation_;
}

int GameLogic::getPopulation() const {
    return population_;
}

bool GameLogic::isPaused() const {
    return params_.paused;
}

GameLogic::Parameters& GameLogic::getParameters() {
    return params_;
}
