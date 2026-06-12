#include "Game.h"
#include "Plant.h"
#include "PlantTypes.h"
#include "Zombie.h"
#include "ZombieTypes.h"
#include "Entity.h"

#include <cstdlib>
#include <ctime>
#include <algorithm>

// ================================================================
//  Constructor
// ================================================================
Game::Game() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

Game::~Game() = default;

// ================================================================
//  Main loop
// ================================================================
void Game::run() {
    sf::RenderWindow window(sf::VideoMode(Config::WINDOW_W, Config::WINDOW_H),
                            "Plants vs Zombies");
    window.setFramerateLimit(60);

    Renderer renderer(window);
    renderer.init();   // load font (non-fatal if missing)

    sf::Clock clock;
    float lag = 0.0f;

    while (window.isOpen() && !m_gameOver && !m_victory) {

        // --- 1. Process input ---
        InputState state = m_input.processEvents(window);
        if (state.quitRequested) {
            window.close();
            return;
        }
        processInput(state);

        // --- 2. Fixed-timestep logic update ---
        float dt = clock.restart().asSeconds();
        // Clamp dt to avoid spiral of death
        if (dt > 0.2f) dt = 0.2f;
        lag += dt;

        while (lag >= Config::TICK_RATE) {
            update(Config::TICK_RATE);
            lag -= Config::TICK_RATE;
        }

        // --- 3. Render ---
        window.clear(sf::Color(80, 140, 80));
        renderer.render(*this);
        window.display();
    }

    // --- End screen ---
    if (window.isOpen()) {
        // Show end screen for a few seconds or until user closes
        sf::Clock endClock;
        while (window.isOpen()) {
            sf::Event ev;
            while (window.pollEvent(ev)) {
                if (ev.type == sf::Event::Closed
                    || ev.type == sf::Event::KeyPressed
                    || ev.type == sf::Event::MouseButtonPressed) {
                    window.close();
                    return;
                }
            }
            window.clear(sf::Color(80, 140, 80));
            renderer.render(*this);
            window.display();

            // Auto-close after 10 seconds
            if (endClock.getElapsedTime().asSeconds() > 10.0f)
                window.close();
        }
    }
}

// ================================================================
//  Input processing
// ================================================================
void Game::processInput(const InputState& state) {
    // Plant card clicks
    for (int i = 0; i < 4; ++i) {
        if (state.plantCardClicked[i]) {
            selectPlant(static_cast<PlantType>(i));
            return;
        }
    }

    // Grid click
    if (state.gridClicked && m_placingMode) {
        placePlant(state.clickedRow, state.clickedCol);
    }

    // Right-click / Escape
    if (state.rightClicked) {
        if (m_placingMode)
            cancelPlacement();
    }
}

void Game::selectPlant(PlantType type) {
    int cost = Config::plantCost(type);
    if (m_sunManager.getSunCount() >= cost) {
        m_selectedPlant = type;
        m_placingMode = true;
    }
}

void Game::placePlant(int row, int col) {
    if (!m_placingMode) return;
    if (row < 0 || row >= Config::ROWS || col < 0 || col >= Config::COLS) return;
    if (m_grid.isOccupied(row, col)) return;

    int cost = Config::plantCost(m_selectedPlant);
    if (!m_sunManager.trySpend(cost)) return;

    std::unique_ptr<Plant> newPlant;
    switch (m_selectedPlant) {
        case PlantType::Peashooter:
            newPlant = std::make_unique<Peashooter>(row, col);
            break;
        case PlantType::Sunflower:
            newPlant = std::make_unique<Sunflower>(row, col);
            break;
        case PlantType::WallNut:
            newPlant = std::make_unique<WallNut>(row, col);
            break;
        case PlantType::CherryBomb:
            newPlant = std::make_unique<CherryBomb>(row, col);
            break;
        default:
            return;
    }

    Plant* rawPtr = newPlant.get();
    m_grid.setPlant(row, col, rawPtr);
    m_plants.push_back(std::move(newPlant));

    m_placingMode = false;
    m_selectedPlant = PlantType::None;
}

void Game::cancelPlacement() {
    m_placingMode = false;
    m_selectedPlant = PlantType::None;
}

// ================================================================
//  Callback: spawn projectile
// ================================================================
void Game::spawnProjectile(int row, float col) {
    auto proj = std::make_unique<Projectile>(row, col);
    m_projectiles.push_back(std::move(proj));
}

// ================================================================
//  Callback: spawn zombie
// ================================================================
void Game::spawnZombie(int row, ZombieType type) {
    std::unique_ptr<Zombie> zombie;
    switch (type) {
        case ZombieType::Normal:
            zombie = std::make_unique<NormalZombie>(row, Config::ZOMBIE_SPAWN_COL);
            break;
        case ZombieType::Cone:
            zombie = std::make_unique<ConeZombie>(row, Config::ZOMBIE_SPAWN_COL);
            break;
        case ZombieType::Bucket:
            zombie = std::make_unique<BucketZombie>(row, Config::ZOMBIE_SPAWN_COL);
            break;
    }
    m_zombies.push_back(std::move(zombie));
}

// ================================================================
//  Callback: add sun
// ================================================================
void Game::addSun(int amount) {
    m_sunManager.addSun(amount);
}

// ================================================================
//  Callback: cherry bomb explosion
// ================================================================
void Game::explodeCherryBomb(int row, int col, int radius, int damage) {
    for (auto& zombie : m_zombies) {
        if (!zombie->isAlive()) continue;
        int zRow = zombie->getRow();
        int zCol = zombie->getCurrentGridCol();
        if (std::abs(zRow - row) <= radius && std::abs(zCol - col) <= radius) {
            zombie->takeDamage(damage);
        }
    }
}

// ================================================================
//  Queries
// ================================================================
bool Game::hasZombieInRow(int row) const {
    for (const auto& z : m_zombies)
        if (z->isAlive() && z->getRow() == row)
            return true;
    return false;
}

bool Game::isCellOccupied(int row, int col) const {
    return m_grid.isOccupied(row, col);
}

int Game::getSunCount() const {
    return m_sunManager.getSunCount();
}

int Game::getCurrentWave() const {
    return m_waveManager.getCurrentWave();
}

int Game::getTotalWaves() const {
    return m_waveManager.getTotalWaves();
}

bool Game::isWaveManagerActive() const {
    return !m_waveManager.allWavesCompleted();
}

// ================================================================
//  Fixed-timestep update  (8 phases)
// ================================================================
void Game::update(float dt) {

    // Phase 1: Sky sun
    m_sunManager.update(dt);

    // Phase 2: Plant actions (shoot, produce sun, fuse)
    for (auto& plant : m_plants) {
        if (!plant->isAlive()) continue;
        plant->update(dt, *this);
    }

    // Phase 3: Projectile movement + collision
    for (auto& proj : m_projectiles) {
        if (!proj->isAlive()) continue;
        proj->update(dt);
    }
    checkProjectileZombieCollisions();

    // Phase 4: Zombie movement
    for (auto& zombie : m_zombies) {
        if (!zombie->isAlive()) continue;
        zombie->update(dt);
    }

    // Phase 5: Zombie-plant eating interaction
    checkZombiePlantCollisions();

    // Phase 6: Wave management
    m_waveManager.update(dt, *this);

    // Phase 7: Win / lose checks
    checkZombieHomeEntry();
    if (m_gameOver) return;

    checkWinCondition();
    if (m_victory) return;

    // Phase 8: Cleanup
    cleanupDeadEntities();
    rebuildGrid();
}

// ================================================================
//  Collision: projectile vs zombie
// ================================================================
void Game::checkProjectileZombieCollisions() {
    for (auto& proj : m_projectiles) {
        if (!proj->isAlive()) continue;

        // Off-screen right
        if (proj->getCol() > Config::COLS + 1.5f) {
            proj->kill();
            continue;
        }

        sf::FloatRect projBounds = proj->getBounds();

        for (auto& zombie : m_zombies) {
            if (!zombie->isAlive()) continue;
            if (zombie->getRow() != proj->getRow()) continue;

            if (projBounds.intersects(zombie->getBounds())) {
                zombie->takeDamage(proj->getDamage());
                proj->kill();
                break;  // one hit per projectile
            }
        }
    }
}

// ================================================================
//  Collision: zombie eating plants
// ================================================================
void Game::checkZombiePlantCollisions() {
    for (auto& zombie : m_zombies) {
        if (!zombie->isAlive()) continue;

        if (zombie->isEating()) {
            // Continue eating current plant
            Plant* plant = m_grid.getPlant(zombie->getRow(), zombie->getCurrentGridCol());
            if (plant && plant->isAlive()) {
                plant->takeDamage(zombie->getDamagePerSecond() * Config::TICK_RATE);
            } else {
                zombie->stopEating();
            }
        } else {
            // Check if zombie walked into a plant cell
            int col = zombie->getCurrentGridCol();
            if (col < 0 || col >= Config::COLS) continue;

            Plant* plant = m_grid.getPlant(zombie->getRow(), col);
            if (plant && plant->isAlive()) {
                if (zombie->getBounds().intersects(plant->getBounds())) {
                    zombie->startEating();
                }
            }
        }
    }
}

// ================================================================
//  Game over: zombie passed left edge
// ================================================================
void Game::checkZombieHomeEntry() {
    for (auto& zombie : m_zombies) {
        if (zombie->isAlive() && zombie->getCol() < -0.5f) {
            m_gameOver = true;
            return;
        }
    }
}

// ================================================================
//  Victory: all waves complete + no zombies alive
// ================================================================
void Game::checkWinCondition() {
    if (m_waveManager.allWavesCompleted()) {
        bool anyAlive = false;
        for (auto& z : m_zombies) {
            if (z->isAlive()) { anyAlive = true; break; }
        }
        if (!anyAlive) {
            m_victory = true;
        }
    }
}

// ================================================================
//  Cleanup dead entities
// ================================================================
void Game::cleanupDeadEntities() {
    // Remove dead projectiles
    m_projectiles.erase(
        std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [](const auto& p) { return !p->isAlive(); }),
        m_projectiles.end()
    );

    // Remove dead zombies
    m_zombies.erase(
        std::remove_if(m_zombies.begin(), m_zombies.end(),
            [](const auto& z) { return !z->isAlive(); }),
        m_zombies.end()
    );

    // Remove dead plants
    m_plants.erase(
        std::remove_if(m_plants.begin(), m_plants.end(),
            [](const auto& p) { return !p->isAlive(); }),
        m_plants.end()
    );
}

// ================================================================
//  Rebuild grid references from living plants
// ================================================================
void Game::rebuildGrid() {
    // Clear all
    for (int r = 0; r < Config::ROWS; ++r)
        for (int c = 0; c < Config::COLS; ++c)
            m_grid.removePlant(r, c);

    // Re-register living plants
    for (auto& plant : m_plants) {
        if (plant->isAlive())
            m_grid.setPlant(plant->getRow(), plant->getGridCol(), plant.get());
    }
}
