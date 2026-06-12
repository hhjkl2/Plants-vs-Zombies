#include "Zombie.h"

Zombie::Zombie(int row, float col, int hp, float speed, int dps, ZombieType type)
    : Entity(row, col, hp)
    , m_speed(speed)
    , m_damagePerSecond(dps)
    , m_zombieType(type)
{}

void Zombie::update(float dt) {
    if (!m_eating) {
        m_col -= m_speed * dt;   // walk left
    }
}

void Zombie::startEating() {
    m_eating = true;
}

void Zombie::stopEating() {
    m_eating = false;
}

sf::FloatRect Zombie::getBounds() const {
    sf::Vector2f topLeft = Config::cellToPixel(m_row, m_col);
    float hw = Config::ZOMBIE_W / 2.0f;
    return sf::FloatRect(
        topLeft.x - hw,
        topLeft.y + Config::CELL_H - Config::ZOMBIE_H,
        Config::ZOMBIE_W,
        Config::ZOMBIE_H
    );
}

EntityType Zombie::getEntityType() const {
    switch (m_zombieType) {
        case ZombieType::Normal: return EntityType::NormalZombie;
        case ZombieType::Cone:   return EntityType::ConeZombie;
        case ZombieType::Bucket: return EntityType::BucketZombie;
    }
    return EntityType::NormalZombie;
}
