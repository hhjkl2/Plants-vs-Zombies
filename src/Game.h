#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <string>

#include "Config.h"
#include "Types.h"
#include "Grid.h"
#include "SunManager.h"
#include "WaveManager.h"
#include "InputHandler.h"
#include "Renderer.h"

class Plant;
class Zombie;
class Projectile;

class Game {
public:
    Game();
    ~Game();

    void run();

    // ============================================================
    //  Called by entities (callbacks)
    // ============================================================
    void spawnProjectile(int row, float col);
    void spawnZombie(int row, ZombieType type);
    void addSun(int amount);
    void explodeCherryBomb(int row, int col, int radius, int damage);

    // ============================================================
    //  Queries for entities
    // ============================================================
    bool hasZombieInRow(int row) const;
    bool isCellOccupied(int row, int col) const;

    // ============================================================
    //  Accessors for Renderer
    // ============================================================
    const std::vector<std::unique_ptr<Plant>>&     getPlants()      const { return m_plants; }
    const std::vector<std::unique_ptr<Zombie>>&    getZombies()     const { return m_zombies; }
    const std::vector<std::unique_ptr<Projectile>>& getProjectiles() const { return m_projectiles; }

    int  getSunCount()       const;
    int  getCurrentWave()    const;
    int  getTotalWaves()     const;
    bool isPlacingMode()     const { return m_placingMode; }
    PlantType getSelectedPlant() const { return m_selectedPlant; }
    bool isGameOver()        const { return m_gameOver; }
    bool isVictory()         const { return m_victory; }
    bool isWaveManagerActive() const;

private:
    // ============================================================
    //  Subsystems
    // ============================================================
    Grid         m_grid;
    SunManager   m_sunManager;
    WaveManager  m_waveManager;
    InputHandler m_input;
    // Renderer is created in run() because it needs the window

    // ============================================================
    //  Entity ownership
    // ============================================================
    std::vector<std::unique_ptr<Plant>>      m_plants;
    std::vector<std::unique_ptr<Zombie>>     m_zombies;
    std::vector<std::unique_ptr<Projectile>> m_projectiles;

    // ============================================================
    //  UI state
    // ============================================================
    PlantType m_selectedPlant = PlantType::None;
    bool      m_placingMode   = false;

    // ============================================================
    //  Game state
    // ============================================================
    bool m_gameOver = false;
    bool m_victory  = false;

    // ============================================================
    //  Internal methods
    // ============================================================
    void processInput(const InputState& state);
    void selectPlant(PlantType type);
    void placePlant(int row, int col);
    void cancelPlacement();

    void update(float dt);

    void checkProjectileZombieCollisions();
    void checkZombiePlantCollisions();
    void checkZombieHomeEntry();
    void checkWinCondition();
    void cleanupDeadEntities();
    void rebuildGrid();
};
