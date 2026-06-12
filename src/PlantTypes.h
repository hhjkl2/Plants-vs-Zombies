#pragma once

#include "Plant.h"

// ================================================================
//  Peashooter
// ================================================================
class Peashooter : public Plant {
public:
    Peashooter(int row, int col);

    void update(float dt, Game& game) override;

    sf::FloatRect getBounds()     const override;
    EntityType    getEntityType() const override { return EntityType::Peashooter; }

private:
    static constexpr int   HP            = Config::HP_PEASHOOTER;
    static constexpr int   COST          = Config::COST_PEASHOOTER;
    static constexpr float FIRE_COOLDOWN = Config::FIRE_COOLDOWN;
};

// ================================================================
//  Sunflower
// ================================================================
class Sunflower : public Plant {
public:
    Sunflower(int row, int col);

    void update(float dt, Game& game) override;

    sf::FloatRect getBounds()     const override;
    EntityType    getEntityType() const override { return EntityType::Sunflower; }

private:
    static constexpr int   HP              = Config::HP_SUNFLOWER;
    static constexpr int   COST            = Config::COST_SUNFLOWER;
    static constexpr float PRODUCE_COOLDOWN = Config::SUN_COOLDOWN;
    static constexpr int   SUN_AMOUNT      = Config::SKY_SUN_AMOUNT;
};

// ================================================================
//  WallNut
// ================================================================
class WallNut : public Plant {
public:
    WallNut(int row, int col);

    void update(float dt, Game& game) override {}  // no-op

    sf::FloatRect getBounds()     const override;
    EntityType    getEntityType() const override { return EntityType::WallNut; }

private:
    static constexpr int HP   = Config::HP_WALLNUT;
    static constexpr int COST = Config::COST_WALLNUT;
};

// ================================================================
//  CherryBomb
// ================================================================
class CherryBomb : public Plant {
public:
    CherryBomb(int row, int col);

    void update(float dt, Game& game) override;

    sf::FloatRect getBounds()     const override;
    EntityType    getEntityType() const override { return EntityType::CherryBomb; }

    bool isReadyToExplode() const { return m_fuseTimer <= 0.0f && !m_exploded; }
    bool isExploded()        const { return m_exploded; }
    void markExploded()            { m_exploded = true; }
    int  getBlastRadius()    const { return Config::CHERRY_RADIUS; }
    int  getBlastDamage()    const { return Config::CHERRY_DAMAGE; }
    float getFuseProgress()  const;  // 0..1, for rendering

private:
    static constexpr int   HP   = Config::HP_CHERRYBOMB;
    static constexpr int   COST = Config::COST_CHERRYBOMB;
    static constexpr float FUSE = Config::CHERRY_FUSE_TIME;

    float m_fuseTimer = FUSE;
    bool  m_exploded  = false;
};
