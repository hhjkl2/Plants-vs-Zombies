#pragma once

#include <SFML/Graphics.hpp>
#include "Config.h"
#include "Types.h"
#include <string>

class Game;  // fwd decl

class Renderer {
public:
    Renderer(sf::RenderWindow& window);

    bool init();    // load font; returns false if font is missing (non-fatal)
    void render(const Game& game);

private:
    sf::RenderWindow& m_window;
    sf::Font          m_font;
    bool              m_hasFont = false;

    // --- Drawing sub-steps ---
    void drawBackground();
    void drawGridLines();
    void drawPlants(const Game& game);
    void drawZombies(const Game& game);
    void drawProjectiles(const Game& game);
    void drawUI(const Game& game);
    void drawPlacementPreview(const Game& game);
    void drawOverlay(const Game& game);

    // --- Entity-specific helpers ---
    void drawPeashooter(sf::Vector2f center);
    void drawSunflower(sf::Vector2f center);
    void drawWallNut(sf::Vector2f center);
    void drawCherryBomb(sf::Vector2f center, float fuseProgress, bool exploded);
    void drawZombieBody(sf::Vector2f pos, ZombieType type, bool eating);
    void drawHPBar(sf::Vector2f pos, int hp, int maxHp, float width);

    // --- UI helpers ---
    void drawPlantCard(PlantType type, int cost, int index,
                       bool selected, bool affordable);
    void drawText(const std::string& str, float x, float y,
                  unsigned int size = 18, sf::Color color = sf::Color::White);
};
