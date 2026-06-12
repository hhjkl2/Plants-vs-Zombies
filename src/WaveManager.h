#pragma once

#include "Config.h"
#include "Types.h"
#include <vector>

class Game;  // fwd decl

// A single spawn event within a wave
struct WaveSpawnEntry {
    ZombieType type;
    int        row;    // -1 means random row
    float      time;   // seconds after wave start
};

// A full wave definition
struct WaveDefinition {
    std::vector<WaveSpawnEntry> spawns;
    float duration;         // seconds; wave ends after this
    float preparationTime;  // seconds of calm before this wave
};

class WaveManager {
public:
    WaveManager();

    void update(float dt, Game& game);

    int  getCurrentWave()     const { return m_currentWave; }
    int  getTotalWaves()      const { return static_cast<int>(m_waves.size()); }
    bool isInWave()           const { return m_inWave; }
    bool allWavesCompleted()  const { return m_waveIndex >= static_cast<int>(m_waves.size()); }
    float getPrepTimeLeft()   const { return m_prepTimer; }

private:
    std::vector<WaveDefinition> m_waves;

    int    m_waveIndex    = 0;      // index into m_waves
    int    m_currentWave  = 0;      // 1-based display number
    bool   m_inWave       = false;
    float  m_prepTimer    = 0.0f;
    float  m_waveTimer    = 0.0f;
    size_t m_spawnIndex   = 0;      // next spawn entry to trigger

    void initWaves();
};
