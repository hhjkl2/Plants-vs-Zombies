#pragma once

#include <SFML/Graphics.hpp>
#include "Types.h"

namespace Config {

// ============================================================
//  Grid
// ============================================================
constexpr int ROWS = 5;
constexpr int COLS = 9;

// ============================================================
//  Window / Pixel layout
// ============================================================
constexpr int WINDOW_W      = 1000;
constexpr int WINDOW_H      = 650;
constexpr int UI_BAR_H      = 80;   // top bar height in pixels

constexpr int CELL_W        = 100;  // cell width in pixels
constexpr int CELL_H        = 100;  // cell height in pixels
constexpr int GRID_LEFT     = 42;   // left edge of the grid
constexpr int GRID_TOP      = 90;   // top edge of the grid (below UI bar)
constexpr int GRID_RIGHT    = GRID_LEFT + COLS * CELL_W;   // 942
constexpr int GRID_BOTTOM   = GRID_TOP  + ROWS * CELL_H;   // 590

// ============================================================
//  Plant card UI in the top bar
// ============================================================
constexpr int CARD_Y        = 10;
constexpr int CARD_H        = 60;
constexpr int CARD_X        = 80;
constexpr int CARD_W        = 90;
constexpr int CARD_GAP      = 10;

// Sun display
constexpr int SUN_ICON_X    = 10;
constexpr int SUN_ICON_Y    = 10;
constexpr int SUN_TEXT_X    = 55;
constexpr int SUN_TEXT_Y    = 15;

// Wave info
constexpr int WAVE_TEXT_X   = 850;
constexpr int WAVE_TEXT_Y   = 20;

// ============================================================
//  Timing
// ============================================================
constexpr float TICK_RATE   = 0.05f;  // 50 ms = 20 ticks/sec

// ============================================================
//  Sun economy
// ============================================================
constexpr int   INITIAL_SUN        = 50;
constexpr float SKY_SUN_INTERVAL   = 7.0f;   // seconds
constexpr int   SKY_SUN_AMOUNT     = 25;

// ============================================================
//  Plant stats
// ============================================================
constexpr int   COST_PEASHOOTER    = 100;
constexpr int   COST_SUNFLOWER     = 50;
constexpr int   COST_WALLNUT       = 50;
constexpr int   COST_CHERRYBOMB    = 150;

constexpr int   HP_PEASHOOTER      = 100;
constexpr int   HP_SUNFLOWER       = 80;
constexpr int   HP_WALLNUT         = 400;
constexpr int   HP_CHERRYBOMB      = 50;

constexpr float FIRE_COOLDOWN      = 1.5f;    // Peashooter: seconds between shots
constexpr float SUN_COOLDOWN       = 10.0f;   // Sunflower: seconds between sun drops
constexpr float CHERRY_FUSE_TIME   = 1.0f;    // CherryBomb: seconds before explosion
constexpr int   CHERRY_DAMAGE      = 1800;    // CherryBomb: one-shot damage
constexpr int   CHERRY_RADIUS      = 1;       // CherryBomb: 3x3 area

// ============================================================
//  Zombie stats
// ============================================================
constexpr int   HP_NORMAL          = 100;
constexpr int   HP_CONE            = 200;
constexpr int   HP_BUCKET          = 400;

constexpr float SPEED_NORMAL       = 0.3f;    // cells per second
constexpr float SPEED_CONE         = 0.3f;
constexpr float SPEED_BUCKET       = 0.25f;

constexpr int   ZOMBIE_DPS         = 10;      // damage per second while eating

// ============================================================
//  Projectile stats
// ============================================================
constexpr int   PROJ_DAMAGE        = 20;
constexpr float PROJ_SPEED         = 2.0f;    // cells per second

// ============================================================
//  Zombie spawn position
// ============================================================
constexpr float ZOMBIE_SPAWN_COL  = static_cast<float>(COLS);  // just off right edge
constexpr int   RANDOM_ROW        = -1;       // sentinel for WaveManager

// ============================================================
//  Entity sizes for rendering (pixels) & collision hitboxes
// ============================================================
constexpr float PLANT_SIZE        = 60.0f;    // width & height
constexpr float ZOMBIE_W          = 50.0f;
constexpr float ZOMBIE_H          = 70.0f;
constexpr float PROJ_RADIUS       = 6.0f;

// ============================================================
//  Utility: convert PlantType → cost
// ============================================================
inline int plantCost(PlantType t) {
    switch (t) {
        case PlantType::Peashooter: return COST_PEASHOOTER;
        case PlantType::Sunflower:  return COST_SUNFLOWER;
        case PlantType::WallNut:    return COST_WALLNUT;
        case PlantType::CherryBomb: return COST_CHERRYBOMB;
        default:                    return 0;
    }
}

// Utility: logical grid position → pixel top-left
inline sf::Vector2f cellToPixel(int row, float col) {
    return { static_cast<float>(GRID_LEFT) + col * CELL_W,
             static_cast<float>(GRID_TOP)  + row * static_cast<float>(CELL_H) };
}

// Utility: pixel → grid cell (returns {-1,-1} if outside grid)
inline std::pair<int, int> pixelToCell(sf::Vector2i pixel) {
    int col = (pixel.x - GRID_LEFT) / CELL_W;
    int row = (pixel.y - GRID_TOP)  / CELL_H;
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS)
        return {-1, -1};
    return {row, col};
}

// Utility: check if pixel is inside grid area
inline bool isInGridArea(sf::Vector2i pixel) {
    return pixel.x >= GRID_LEFT && pixel.x < GRID_RIGHT
        && pixel.y >= GRID_TOP  && pixel.y < GRID_BOTTOM;
}

} // namespace Config
