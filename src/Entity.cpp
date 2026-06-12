#include "Entity.h"
#include "Config.h"
#include <algorithm>

// ================================================================
//  Entity
// ================================================================
Entity::Entity(int row, float col, int hp)
    : m_row(row), m_col(col), m_hp(static_cast<float>(hp)), m_maxHp(static_cast<float>(hp))
{}

void Entity::takeDamage(float amount) {
    m_hp = std::max(0.0f, m_hp - amount);
    if (m_hp <= 0.0f)
        m_alive = false;
}

void Entity::kill() {
    m_alive = false;
}

// ================================================================
//  Projectile
// ================================================================
Projectile::Projectile(int row, float startCol)
    : Entity(row, startCol, 1)          // 1 HP — destroyed on first collision
    , m_damage(Config::PROJ_DAMAGE)
    , m_speed(Config::PROJ_SPEED)
{}

void Projectile::update(float dt) {
    m_col += m_speed * dt;   // move right
}

sf::FloatRect Projectile::getBounds() const {
    // Align Y with zombie mid-body so collisions actually overlap.
    // Zombie is at: cellTL.y + CELL_H - ZOMBIE_H, height ZOMBIE_H → mid = cellTL.y + CELL_H - ZOMBIE_H/2
    sf::Vector2f cellTL = Config::cellToPixel(m_row, m_col);
    float r = Config::PROJ_RADIUS;
    float cx = cellTL.x;
    float cy = cellTL.y + Config::CELL_H - Config::ZOMBIE_H / 2.0f;
    return sf::FloatRect(cx - r, cy - r, r * 2.0f, r * 2.0f);
}
