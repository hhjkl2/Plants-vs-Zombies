#pragma once

#include "Entity.h"
#include "Config.h"
#include <string>

class Game;  // fwd decl

class Plant : public Entity {
public:
    Plant(int row, int col, int hp, int cost, const std::string& name);

    // --- The real update used by Game: receives Game& for callbacks ---
    virtual void update(float dt, Game& game) = 0;

    // --- Seal the Entity update — never called directly ---
    void update(float dt) override final {}

    // --- Queries ---
    int  getCost()    const { return m_cost; }
    int  getGridCol() const { return static_cast<int>(m_col); }
    const std::string& getName() const { return m_name; }

protected:
    int         m_cost;
    std::string m_name;
    float       m_cooldown = 0.0f;
};
