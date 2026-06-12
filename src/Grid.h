#pragma once

#include "Config.h"

class Plant;   // fwd decl

class Grid {
public:
    Grid();

    bool   isOccupied(int row, int col) const;
    Plant* getPlant(int row, int col) const;

    void   setPlant(int row, int col, Plant* plant);
    void   removePlant(int row, int col);

    // Check whether a plant exists in a specific row (used by Peashooter)
    bool   hasPlantInRow(int row) const;

private:
    Plant* m_cells[Config::ROWS][Config::COLS] = {};
};
