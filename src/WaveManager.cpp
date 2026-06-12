#include "WaveManager.h"
#include "Game.h"

WaveManager::WaveManager() {
    initWaves();
    // First wave preparation
    if (!m_waves.empty())
        m_prepTimer = m_waves[0].preparationTime;
}

void WaveManager::initWaves() {
    m_waves = {
        // Wave 1: simple introduction
        {
            .spawns = {
                {ZombieType::Normal, Config::RANDOM_ROW, 0.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 5.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 10.0f},
            },
            .duration = 20.0f,
            .preparationTime = 15.0f,
        },
        // Wave 2: mixed types
        {
            .spawns = {
                {ZombieType::Normal, Config::RANDOM_ROW, 0.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 2.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 4.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 6.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 10.0f},
            },
            .duration = 25.0f,
            .preparationTime = 10.0f,
        },
        // Wave 3: bucket first appearance + more zombies
        {
            .spawns = {
                {ZombieType::Cone,   Config::RANDOM_ROW, 0.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 0.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 3.0f},
                {ZombieType::Bucket, Config::RANDOM_ROW, 5.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 8.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 10.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 12.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 12.0f},
            },
            .duration = 30.0f,
            .preparationTime = 15.0f,
        },
        // Wave 4: final horde
        {
            .spawns = {
                {ZombieType::Normal, Config::RANDOM_ROW, 0.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 0.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 0.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 2.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 2.0f},
                {ZombieType::Bucket, Config::RANDOM_ROW, 4.0f},
                {ZombieType::Bucket, Config::RANDOM_ROW, 6.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 8.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 8.0f},
                {ZombieType::Normal, Config::RANDOM_ROW, 10.0f},
                {ZombieType::Cone,   Config::RANDOM_ROW, 12.0f},
                {ZombieType::Bucket, Config::RANDOM_ROW, 15.0f},
            },
            .duration = 40.0f,
            .preparationTime = 20.0f,
        },
    };
}

void WaveManager::update(float dt, Game& game) {
    if (allWavesCompleted()) return;

    if (!m_inWave) {
        // --- Preparation phase ---
        m_prepTimer -= dt;
        if (m_prepTimer <= 0.0f) {
            m_inWave = true;
            m_currentWave++;
            m_waveTimer = 0.0f;
            m_spawnIndex = 0;
        }
    } else {
        // --- Active wave ---
        m_waveTimer += dt;
        const auto& wave = m_waves[m_waveIndex];

        // Spawn zombies according to timeline
        while (m_spawnIndex < wave.spawns.size()
               && m_waveTimer >= wave.spawns[m_spawnIndex].time)
        {
            const auto& entry = wave.spawns[m_spawnIndex];
            int row = entry.row;
            if (row == Config::RANDOM_ROW)
                row = std::rand() % Config::ROWS;
            game.spawnZombie(row, entry.type);
            ++m_spawnIndex;
        }

        // Wave complete: all spawns done AND duration exceeded
        if (m_spawnIndex >= wave.spawns.size() && m_waveTimer >= wave.duration) {
            m_inWave = false;
            ++m_waveIndex;

            // Start prep for next wave (if any)
            if (!allWavesCompleted())
                m_prepTimer = m_waves[m_waveIndex].preparationTime;
        }
    }
}
