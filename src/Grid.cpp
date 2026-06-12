#include "Grid.h"
#include "Plant.h"

Grid::Grid() {
    for (int r = 0; r < Config::ROWS; ++r)
        for (int c = 0; c < Config::COLS; ++c)
            m_cells[r][c] = nullptr;
}

bool Grid::isOccupied(int row, int col) const {
    if (row < 0 || row >= Config::ROWS || col < 0 || col >= Config::COLS)
        return false;
    return m_cells[row][col] != nullptr;
}

Plant* Grid::getPlant(int row, int col) const {
    if (row < 0 || row >= Config::ROWS || col < 0 || col >= Config::COLS)
        return nullptr;
    return m_cells[row][col];
}

void Grid::setPlant(int row, int col, Plant* plant) {
    if (row >= 0 && row < Config::ROWS && col >= 0 && col < Config::COLS)
        m_cells[row][col] = plant;
}

void Grid::removePlant(int row, int col) {
    if (row >= 0 && row < Config::ROWS && col >= 0 && col < Config::COLS)
        m_cells[row][col] = nullptr;
}

bool Grid::hasPlantInRow(int row) const {
    for (int c = 0; c < Config::COLS; ++c)
        if (m_cells[row][c] != nullptr)
            return true;
    return false;
}
