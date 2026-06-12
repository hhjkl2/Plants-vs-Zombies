#include "PlantTypes.h"
#include "Game.h"

// ================================================================
//  Peashooter
// ================================================================
Peashooter::Peashooter(int row, int col)
    : Plant(row, col, HP, COST, "Peashooter")
{}

void Peashooter::update(float dt, Game& game) {
    m_cooldown -= dt;
    if (m_cooldown <= 0.0f) {
        // Only fire if there is at least one zombie in this row
        if (game.hasZombieInRow(m_row)) {
            game.spawnProjectile(m_row, m_col + 1.0f);
            m_cooldown = FIRE_COOLDOWN;
        } else {
            // Keep cooldown ready at 0 so first shot fires immediately
            m_cooldown = 0.0f;
        }
    }
}

sf::FloatRect Peashooter::getBounds() const {
    sf::Vector2f topLeft = Config::cellToPixel(m_row, getGridCol());
    float half = Config::PLANT_SIZE / 2.0f;
    float cx = topLeft.x + Config::CELL_W / 2.0f;
    float cy = topLeft.y + Config::CELL_H / 2.0f;
    return sf::FloatRect(cx - half, cy - half, Config::PLANT_SIZE, Config::PLANT_SIZE);
}

// ================================================================
//  Sunflower
// ================================================================
Sunflower::Sunflower(int row, int col)
    : Plant(row, col, HP, COST, "Sunflower")
{}

void Sunflower::update(float dt, Game& game) {
    m_cooldown -= dt;
    if (m_cooldown <= 0.0f) {
        game.addSun(SUN_AMOUNT);
        m_cooldown = PRODUCE_COOLDOWN;
    }
}

sf::FloatRect Sunflower::getBounds() const {
    sf::Vector2f topLeft = Config::cellToPixel(m_row, getGridCol());
    float half = Config::PLANT_SIZE / 2.0f;
    float cx = topLeft.x + Config::CELL_W / 2.0f;
    float cy = topLeft.y + Config::CELL_H / 2.0f;
    return sf::FloatRect(cx - half, cy - half, Config::PLANT_SIZE, Config::PLANT_SIZE);
}

// ================================================================
//  WallNut
// ================================================================
WallNut::WallNut(int row, int col)
    : Plant(row, col, HP, COST, "WallNut")
{}

sf::FloatRect WallNut::getBounds() const {
    sf::Vector2f topLeft = Config::cellToPixel(m_row, getGridCol());
    float half = Config::PLANT_SIZE / 2.0f;
    float cx = topLeft.x + Config::CELL_W / 2.0f;
    float cy = topLeft.y + Config::CELL_H / 2.0f;
    return sf::FloatRect(cx - half, cy - half, Config::PLANT_SIZE, Config::PLANT_SIZE);
}

// ================================================================
//  CherryBomb
// ================================================================
CherryBomb::CherryBomb(int row, int col)
    : Plant(row, col, HP, COST, "CherryBomb")
{}

void CherryBomb::update(float dt, Game& game) {
    if (m_exploded) return;
    m_fuseTimer -= dt;
    if (m_fuseTimer <= 0.0f && !m_exploded) {
        game.explodeCherryBomb(m_row, getGridCol(), getBlastRadius(), getBlastDamage());
        m_exploded = true;
        kill();
    }
}

float CherryBomb::getFuseProgress() const {
    if (m_exploded) return 1.0f;
    return 1.0f - (m_fuseTimer / FUSE);
}

sf::FloatRect CherryBomb::getBounds() const {
    sf::Vector2f topLeft = Config::cellToPixel(m_row, getGridCol());
    float half = Config::PLANT_SIZE / 2.0f;
    float cx = topLeft.x + Config::CELL_W / 2.0f;
    float cy = topLeft.y + Config::CELL_H / 2.0f;
    return sf::FloatRect(cx - half, cy - half, Config::PLANT_SIZE, Config::PLANT_SIZE);
}
