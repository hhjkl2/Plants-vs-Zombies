#include "Renderer.h"
#include "Game.h"
#include "PlantTypes.h"
#include "Zombie.h"
#include <sstream>
#include <cmath>

Renderer::Renderer(sf::RenderWindow& window)
    : m_window(window)
{}

bool Renderer::init() {
    // Try loading font from current directory (copied by CMake) and assets/
    if (m_font.loadFromFile("font.ttf")) {
        m_hasFont = true;
        return true;
    }
    if (m_font.loadFromFile("../assets/font.ttf")) {
        m_hasFont = true;
        return true;
    }
    // Font missing — will draw text as colored rectangles instead
    m_hasFont = false;
    return false;
}

// ================================================================
//  Main render
// ================================================================
void Renderer::render(const Game& game) {
    drawBackground();
    drawGridLines();
    drawPlants(game);
    drawZombies(game);
    drawProjectiles(game);
    drawPlacementPreview(game);
    drawUI(game);

    if (game.isGameOver() || game.isVictory())
        drawOverlay(game);
}

// ================================================================
//  Background
// ================================================================
void Renderer::drawBackground() {
    // Top UI bar — dark green
    sf::RectangleShape topBar(sf::Vector2f(Config::WINDOW_W, Config::UI_BAR_H));
    topBar.setPosition(0, 0);
    topBar.setFillColor(sf::Color(30, 60, 30));
    m_window.draw(topBar);

    // Lawn area — lighter green
    sf::RectangleShape lawn(sf::Vector2f(Config::WINDOW_W,
        Config::WINDOW_H - Config::UI_BAR_H));
    lawn.setPosition(0, Config::UI_BAR_H);
    lawn.setFillColor(sf::Color(80, 150, 50));
    m_window.draw(lawn);
}

// ================================================================
//  Grid lines
// ================================================================
void Renderer::drawGridLines() {
    sf::Color lineColor(50, 120, 30, 100);  // semi-transparent dark green

    // Horizontal lines
    for (int r = 0; r <= Config::ROWS; ++r) {
        sf::RectangleShape line(sf::Vector2f(Config::COLS * Config::CELL_W, 2));
        line.setPosition(Config::GRID_LEFT, Config::GRID_TOP + r * Config::CELL_H);
        line.setFillColor(lineColor);
        m_window.draw(line);
    }

    // Vertical lines
    for (int c = 0; c <= Config::COLS; ++c) {
        sf::RectangleShape line(sf::Vector2f(2, Config::ROWS * Config::CELL_H));
        line.setPosition(Config::GRID_LEFT + c * Config::CELL_W, Config::GRID_TOP);
        line.setFillColor(lineColor);
        m_window.draw(line);
    }
}

// ================================================================
//  Plants
// ================================================================
void Renderer::drawPlants(const Game& game) {
    for (const auto& plant : game.getPlants()) {
        if (!plant->isAlive()) continue;

        sf::Vector2f cellTL = Config::cellToPixel(plant->getRow(), plant->getGridCol());
        float cx = cellTL.x + Config::CELL_W / 2.0f;
        float cy = cellTL.y + Config::CELL_H / 2.0f;
        sf::Vector2f center(cx, cy);

        switch (plant->getEntityType()) {
            case EntityType::Peashooter: drawPeashooter(center); break;
            case EntityType::Sunflower:  drawSunflower(center);  break;
            case EntityType::WallNut:    drawWallNut(center);    break;
            case EntityType::CherryBomb: {
                const CherryBomb* cb = dynamic_cast<const CherryBomb*>(plant.get());
                float fuse = cb ? cb->getFuseProgress() : 0.0f;
                bool exploded = cb ? cb->isExploded() : false;
                drawCherryBomb(center, fuse, exploded);
                break;
            }
            default: break;
        }

        // HP bar for damaged plants
        if (plant->getHp() < plant->getMaxHp()) {
            sf::Vector2f hpPos(cx - 25, cellTL.y + Config::CELL_H - 10);
            drawHPBar(hpPos, plant->getHp(), plant->getMaxHp(), 50);
        }
    }
}

void Renderer::drawPeashooter(sf::Vector2f center) {
    // Main body — green circle
    sf::CircleShape body(26);
    body.setPosition(center.x - 26, center.y - 26);
    body.setFillColor(sf::Color(34, 180, 34));
    body.setOutlineColor(sf::Color(20, 120, 20));
    body.setOutlineThickness(2);
    m_window.draw(body);

    // Barrel — dark green rectangle
    sf::RectangleShape barrel(sf::Vector2f(14, 7));
    barrel.setPosition(center.x + 8, center.y - 3.5f);
    barrel.setFillColor(sf::Color(15, 80, 15));
    m_window.draw(barrel);

    // Mouth circle
    sf::CircleShape mouth(6);
    mouth.setPosition(center.x - 10, center.y + 8);
    mouth.setFillColor(sf::Color(80, 50, 20));
    m_window.draw(mouth);
}

void Renderer::drawSunflower(sf::Vector2f center) {
    // Petals — yellow circle
    sf::CircleShape petals(28);
    petals.setPosition(center.x - 28, center.y - 28);
    petals.setFillColor(sf::Color(255, 210, 0));
    petals.setOutlineColor(sf::Color(200, 160, 0));
    petals.setOutlineThickness(2);
    m_window.draw(petals);

    // Center — brown
    sf::CircleShape face(14);
    face.setPosition(center.x - 14, center.y - 14);
    face.setFillColor(sf::Color(100, 60, 20));
    m_window.draw(face);

    // Smile
    sf::CircleShape smile(13);
    smile.setPosition(center.x - 14, center.y - 10);
    smile.setFillColor(sf::Color(255, 210, 0));
    m_window.draw(smile);
    sf::RectangleShape cover(sf::Vector2f(28, 10));
    cover.setPosition(center.x - 14, center.y - 10);
    cover.setFillColor(sf::Color(100, 60, 20));
    m_window.draw(cover);
}

void Renderer::drawWallNut(sf::Vector2f center) {
    // Body — brown rounded rectangle (approximated with rect + outline)
    float half = 28;
    sf::RectangleShape body(sf::Vector2f(half * 2, half * 2));
    body.setPosition(center.x - half, center.y - half);
    body.setFillColor(sf::Color(160, 110, 50));
    body.setOutlineColor(sf::Color(120, 80, 30));
    body.setOutlineThickness(3);
    m_window.draw(body);

    // Eyes
    sf::CircleShape eye(5);
    eye.setFillColor(sf::Color::Black);
    eye.setPosition(center.x - 12, center.y - 14);
    m_window.draw(eye);
    eye.setPosition(center.x + 4, center.y - 14);
    m_window.draw(eye);

    // Mouth — wavy line (approximate with rect)
    sf::RectangleShape mouth(sf::Vector2f(18, 3));
    mouth.setPosition(center.x - 9, center.y + 6);
    mouth.setFillColor(sf::Color::Black);
    m_window.draw(mouth);
}

void Renderer::drawCherryBomb(sf::Vector2f center, float fuseProgress, bool exploded) {
    if (exploded) return;  // exploded cherrybombs are invisible

    // Fuse blinking — alpha oscillates
    int alpha = 255;
    if (fuseProgress > 0.5f) {
        // Flash faster as fuse progresses
        float freq = (fuseProgress > 0.8f) ? 20.0f : 10.0f;
        alpha = static_cast<int>(128 + 127 * std::sin(fuseProgress * freq * 3.14159f * 2));
    }

    // Left cherry
    sf::CircleShape cherry1(18);
    cherry1.setPosition(center.x - 24, center.y - 18);
    cherry1.setFillColor(sf::Color(220, 20, 20, alpha));
    cherry1.setOutlineColor(sf::Color(160, 0, 0));
    cherry1.setOutlineThickness(2);
    m_window.draw(cherry1);

    // Right cherry
    sf::CircleShape cherry2(18);
    cherry2.setPosition(center.x + 2, center.y - 18);
    cherry2.setFillColor(sf::Color(220, 20, 20, alpha));
    cherry2.setOutlineColor(sf::Color(160, 0, 0));
    cherry2.setOutlineThickness(2);
    m_window.draw(cherry2);

    // Stems
    sf::RectangleShape stem1(sf::Vector2f(2, 10));
    stem1.setPosition(center.x - 7, center.y - 26);
    stem1.setFillColor(sf::Color(30, 120, 30, alpha));
    m_window.draw(stem1);
    sf::RectangleShape stem2(sf::Vector2f(2, 10));
    stem2.setPosition(center.x + 14, center.y - 26);
    stem2.setFillColor(sf::Color(30, 120, 30, alpha));
    m_window.draw(stem2);
}

// ================================================================
//  Zombies
// ================================================================
void Renderer::drawZombies(const Game& game) {
    for (const auto& zombie : game.getZombies()) {
        if (!zombie->isAlive()) continue;

        sf::Vector2f pos = Config::cellToPixel(zombie->getRow(), zombie->getCol());
        // Adjust: zombie bottom-aligns to cell bottom
        pos.y += Config::CELL_H - Config::ZOMBIE_H;

        drawZombieBody(pos, zombie->getZombieType(), zombie->isEating());

        // HP bar
        drawHPBar(sf::Vector2f(pos.x - 25, pos.y - 8),
                  zombie->getHp(), zombie->getMaxHp(), 50);
    }
}

void Renderer::drawZombieBody(sf::Vector2f pos, ZombieType type, bool eating) {
    float cx = pos.x;
    float cy = pos.y;

    // Legs
    sf::RectangleShape legL(sf::Vector2f(8, 20));
    legL.setPosition(cx - 6, cy + 50);
    legL.setFillColor(sf::Color(60, 60, 60));
    m_window.draw(legL);
    sf::RectangleShape legR(sf::Vector2f(8, 20));
    legR.setPosition(cx + 8, cy + 50);
    legR.setFillColor(sf::Color(60, 60, 60));
    m_window.draw(legR);

    // Body — gray/khaki rectangle
    sf::Color bodyColor = (type == ZombieType::Bucket)
        ? sf::Color(70, 70, 70)
        : sf::Color(110, 110, 100);
    sf::RectangleShape torso(sf::Vector2f(28, 35));
    torso.setPosition(cx - 5, cy + 20);
    torso.setFillColor(bodyColor);
    m_window.draw(torso);

    // Arms
    sf::RectangleShape armL(sf::Vector2f(6, 25));
    armL.setPosition(cx - 11, cy + 22);
    armL.setFillColor(bodyColor);
    m_window.draw(armL);
    sf::RectangleShape armR(sf::Vector2f(6, 25));
    armR.setPosition(cx + 15, cy + 22);
    armR.setFillColor(bodyColor);
    m_window.draw(armR);

    // Head — skin circle
    sf::Color skin(160, 200, 140);
    sf::CircleShape head(14);
    head.setPosition(cx - 4, cy - 4);
    head.setFillColor(skin);
    m_window.draw(head);

    // Eyes
    sf::CircleShape eye(3);
    eye.setFillColor(sf::Color::White);
    eye.setPosition(cx, cy + 2);
    m_window.draw(eye);
    eye.setPosition(cx + 8, cy + 2);
    m_window.draw(eye);

    // Pupils
    eye.setRadius(1.5f);
    eye.setFillColor(sf::Color::Red);
    eye.setPosition(cx + 1, cy + 3.5f);
    m_window.draw(eye);
    eye.setPosition(cx + 9, cy + 3.5f);
    m_window.draw(eye);

    // Mouth — open wider if eating
    float mouthH = eating ? 5.0f : 2.0f;
    sf::RectangleShape mouth(sf::Vector2f(8, mouthH));
    mouth.setPosition(cx + 2, cy + 12);
    mouth.setFillColor(sf::Color(60, 20, 20));
    m_window.draw(mouth);

    // Hat / headgear based on type
    if (type == ZombieType::Cone) {
        // Traffic cone — orange triangle
        sf::ConvexShape cone;
        cone.setPointCount(3);
        cone.setPoint(0, sf::Vector2f(cx + 3,  cy - 10));  // top
        cone.setPoint(1, sf::Vector2f(cx - 4,  cy + 4));   // bottom-left
        cone.setPoint(2, sf::Vector2f(cx + 16, cy + 4));   // bottom-right
        cone.setFillColor(sf::Color(255, 140, 0));
        cone.setOutlineColor(sf::Color(200, 100, 0));
        cone.setOutlineThickness(1);
        m_window.draw(cone);
    } else if (type == ZombieType::Bucket) {
        // Metal bucket
        sf::RectangleShape bucket(sf::Vector2f(22, 14));
        bucket.setPosition(cx - 3, cy - 8);
        bucket.setFillColor(sf::Color(90, 90, 100));
        bucket.setOutlineColor(sf::Color(60, 60, 70));
        bucket.setOutlineThickness(2);
        m_window.draw(bucket);
        // Handle
        sf::RectangleShape handle(sf::Vector2f(18, 2));
        handle.setPosition(cx - 1, cy - 12);
        handle.setFillColor(sf::Color(130, 130, 140));
        m_window.draw(handle);
    }
}

// ================================================================
//  Projectiles
// ================================================================
void Renderer::drawProjectiles(const Game& game) {
    for (const auto& proj : game.getProjectiles()) {
        if (!proj->isAlive()) continue;

        sf::Vector2f pos = Config::cellToPixel(proj->getRow(), proj->getCol());
        float r = Config::PROJ_RADIUS;
        // Align with zombie mid-body (same Y as Projectile::getBounds)
        float cy = pos.y + Config::CELL_H - Config::ZOMBIE_H / 2.0f;

        sf::CircleShape pea(r);
        pea.setPosition(pos.x - r, cy - r);
        pea.setFillColor(sf::Color(50, 210, 50));
        pea.setOutlineColor(sf::Color(20, 150, 20));
        pea.setOutlineThickness(1);
        m_window.draw(pea);
    }
}

// ================================================================
//  Placement preview
// ================================================================
void Renderer::drawPlacementPreview(const Game& game) {
    if (!game.isPlacingMode()) return;

    // Get mouse position in window
    sf::Vector2i mousePixel = sf::Mouse::getPosition(m_window);

    if (!Config::isInGridArea(mousePixel)) return;

    auto [row, col] = Config::pixelToCell(mousePixel);
    if (row < 0 || col < 0) return;

    // Check if cell is occupied
    if (game.isCellOccupied(row, col)) return;

    // Can afford?
    bool canAfford = game.getSunCount() >= Config::plantCost(game.getSelectedPlant());

    sf::Vector2f cellTL = Config::cellToPixel(row, static_cast<float>(col));
    float cx = cellTL.x + Config::CELL_W / 2.0f;
    float cy = cellTL.y + Config::CELL_H / 2.0f;

    // Semi-transparent shape
    sf::Color previewColor = canAfford
        ? sf::Color(255, 255, 255, 100)
        : sf::Color(255, 0, 0, 80);

    sf::RectangleShape preview(sf::Vector2f(Config::PLANT_SIZE, Config::PLANT_SIZE));
    preview.setPosition(cx - Config::PLANT_SIZE / 2.0f, cy - Config::PLANT_SIZE / 2.0f);
    preview.setFillColor(previewColor);
    preview.setOutlineColor(canAfford ? sf::Color::Green : sf::Color::Red);
    preview.setOutlineThickness(2);
    m_window.draw(preview);
}

// ================================================================
//  UI bar
// ================================================================
void Renderer::drawUI(const Game& game) {
    // --- Sun counter ---
    // Sun icon (yellow circle)
    sf::CircleShape sunIcon(14);
    sunIcon.setPosition(Config::SUN_ICON_X, Config::SUN_ICON_Y + 2);
    sunIcon.setFillColor(sf::Color(255, 220, 50));
    sunIcon.setOutlineColor(sf::Color(200, 170, 20));
    sunIcon.setOutlineThickness(2);
    m_window.draw(sunIcon);

    // Sun count text
    std::string sunStr = std::to_string(game.getSunCount());
    drawText(sunStr, Config::SUN_TEXT_X, Config::SUN_TEXT_Y, 22, sf::Color(255, 220, 50));

    // --- Plant cards ---
    for (int i = 0; i < static_cast<int>(PlantType::Count); ++i) {
        PlantType pt = static_cast<PlantType>(i);
        int cost = Config::plantCost(pt);
        bool canAfford = game.getSunCount() >= cost;
        bool isSelected = game.isPlacingMode() && game.getSelectedPlant() == pt;
        drawPlantCard(pt, cost, i, isSelected, canAfford);
    }

    // --- Wave info ---
    std::string waveStr;
    if (game.isWaveManagerActive()) {
        waveStr = "Wave: " + std::to_string(game.getCurrentWave())
                + "/" + std::to_string(game.getTotalWaves());
    } else {
        waveStr = "Final Wave!";
    }
    drawText(waveStr, Config::WAVE_TEXT_X, Config::WAVE_TEXT_Y, 18, sf::Color::White);
}

void Renderer::drawPlantCard(PlantType type, int cost, int index,
                              bool selected, bool affordable) {
    float x = Config::CARD_X + index * (Config::CARD_W + Config::CARD_GAP);
    float y = Config::CARD_Y;

    // Card background
    sf::RectangleShape card(sf::Vector2f(Config::CARD_W, Config::CARD_H));
    card.setPosition(x, y);

    if (selected) {
        card.setFillColor(sf::Color(60, 100, 40));
        card.setOutlineColor(sf::Color(255, 220, 50));
        card.setOutlineThickness(3);
    } else if (!affordable) {
        card.setFillColor(sf::Color(60, 60, 60));
        card.setOutlineColor(sf::Color(100, 100, 100));
        card.setOutlineThickness(1);
    } else {
        card.setFillColor(sf::Color(50, 80, 40));
        card.setOutlineColor(sf::Color(80, 120, 60));
        card.setOutlineThickness(1);
    }
    m_window.draw(card);

    // Mini plant icon (small colored shape)
    float iconCX = x + 20;
    float iconCY = y + 15;
    sf::Color iconColor;
    switch (type) {
        case PlantType::Peashooter: iconColor = sf::Color(34, 180, 34);  break;
        case PlantType::Sunflower:  iconColor = sf::Color(255, 210, 0); break;
        case PlantType::WallNut:    iconColor = sf::Color(160, 110, 50); break;
        case PlantType::CherryBomb: iconColor = sf::Color(220, 20, 20);  break;
        default: iconColor = sf::Color::White; break;
    }

    sf::CircleShape icon(10);
    icon.setPosition(iconCX - 10, iconCY - 10);
    icon.setFillColor(iconColor);
    m_window.draw(icon);

    // Plant name
    std::string name;
    switch (type) {
        case PlantType::Peashooter: name = "Pea"; break;
        case PlantType::Sunflower:  name = "Sun"; break;
        case PlantType::WallNut:    name = "Wall"; break;
        case PlantType::CherryBomb: name = "Bomb"; break;
        default: break;
    }
    sf::Color nameColor = affordable ? sf::Color::White : sf::Color(150, 150, 150);
    drawText(name, x + 35, y + 5, 13, nameColor);

    // Cost
    std::string costStr = std::to_string(cost);
    sf::Color costColor = affordable ? sf::Color(255, 220, 50) : sf::Color(200, 50, 50);
    drawText(costStr, x + 35, y + 25, 16, costColor);
    drawText("sun", x + 35, y + 41, 10, sf::Color(180, 180, 180));
}

// ================================================================
//  HP bar
// ================================================================
void Renderer::drawHPBar(sf::Vector2f pos, int hp, int maxHp, float width) {
    float ratio = static_cast<float>(hp) / static_cast<float>(maxHp);
    float h = 4;

    // Background (red)
    sf::RectangleShape bg(sf::Vector2f(width, h));
    bg.setPosition(pos);
    bg.setFillColor(sf::Color(60, 10, 10));
    m_window.draw(bg);

    // Foreground (green→yellow→red based on ratio)
    sf::Color fgColor;
    if (ratio > 0.5f)
        fgColor = sf::Color(50, 200, 50);
    else if (ratio > 0.25f)
        fgColor = sf::Color(220, 200, 30);
    else
        fgColor = sf::Color(220, 30, 30);

    sf::RectangleShape fg(sf::Vector2f(width * ratio, h));
    fg.setPosition(pos);
    fg.setFillColor(fgColor);
    m_window.draw(fg);
}

// ================================================================
//  Overlay (Game Over / Victory)
// ================================================================
void Renderer::drawOverlay(const Game& game) {
    // Dim background
    sf::RectangleShape dim(sf::Vector2f(Config::WINDOW_W, Config::WINDOW_H));
    dim.setFillColor(sf::Color(0, 0, 0, 180));
    m_window.draw(dim);

    // Message
    std::string msg = game.isVictory() ? "VICTORY!" : "GAME OVER";
    sf::Color msgColor = game.isVictory() ? sf::Color(255, 220, 50) : sf::Color(220, 30, 30);
    drawText(msg, Config::WINDOW_W / 2.0f - 100, Config::WINDOW_H / 2.0f - 40,
             48, msgColor);

    std::string sub = game.isVictory()
        ? "All zombies have been defeated!"
        : "The zombies ate your brains!";
    drawText(sub, Config::WINDOW_W / 2.0f - 160, Config::WINDOW_H / 2.0f + 30,
             20, sf::Color::White);

    drawText("Press any key or close window to exit",
             Config::WINDOW_W / 2.0f - 150, Config::WINDOW_H / 2.0f + 70,
             16, sf::Color(180, 180, 180));
}

// ================================================================
//  Text helper
// ================================================================
void Renderer::drawText(const std::string& str, float x, float y,
                         unsigned int size, sf::Color color) {
    if (m_hasFont) {
        sf::Text text(str, m_font, size);
        text.setPosition(x, y);
        text.setFillColor(color);
        m_window.draw(text);
    }
    // Without a font we simply skip text; shapes alone convey enough info.
    // The plant cards still show colored icons and the sun count is visible
    // via the yellow icon. The game is playable without text.
}
