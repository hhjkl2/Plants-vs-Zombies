#pragma once

#include "Entity.h"
#include "Config.h"
#include <cmath>

class Zombie : public Entity {
public:
    Zombie(int row, float col, int hp, float speed, int dps, ZombieType type);

    void update(float dt) override;

    // --- Eating state (controlled by Game) ---
    void startEating();
    void stopEating();
    bool isEating() const { return m_eating; }

    // --- Queries ---
    int        getCurrentGridCol()   const { return static_cast<int>(std::floor(m_col)); }
    float      getSpeed()            const { return m_speed; }
    int        getDamagePerSecond()  const { return m_damagePerSecond; }
    ZombieType getZombieType()       const { return m_zombieType; }

    // --- SFML ---
    sf::FloatRect getBounds()     const override;
    EntityType    getEntityType() const override;

protected:
    float      m_speed;
    int        m_damagePerSecond;
    bool       m_eating = false;
    ZombieType m_zombieType;
};
