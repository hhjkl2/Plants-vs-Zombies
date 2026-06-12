#pragma once

#include <SFML/Graphics.hpp>
#include "Types.h"

class Entity {
public:
    Entity(int row, float col, int hp);
    virtual ~Entity() = default;

    // --- Per-tick logic ---
    virtual void update(float dt) = 0;

    // --- SFML rendering / collision interface ---
    virtual sf::FloatRect getBounds() const = 0;
    virtual EntityType    getEntityType() const = 0;

    // --- Common ---
    void takeDamage(float amount);
    void kill();
    bool isAlive()  const { return m_alive; }
    int  getRow()   const { return m_row; }
    float getCol()  const { return m_col; }
    int  getHp()    const { return static_cast<int>(m_hp); }
    int  getMaxHp() const { return static_cast<int>(m_maxHp); }

protected:
    int   m_row;
    float m_col;
    bool  m_alive = true;
    float m_hp;
    float m_maxHp;
};

// ================================================================
//  Projectile  (pea bullet)
// ================================================================
class Projectile : public Entity {
public:
    Projectile(int row, float startCol);

    void update(float dt) override;

    sf::FloatRect getBounds()     const override;
    EntityType    getEntityType() const override { return EntityType::Projectile; }

    int   getDamage() const { return m_damage; }
    float getSpeed()  const { return m_speed; }

private:
    int   m_damage;
    float m_speed;
};
