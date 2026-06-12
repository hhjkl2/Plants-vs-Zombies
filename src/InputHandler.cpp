#include "InputHandler.h"

InputState InputHandler::processEvents(sf::RenderWindow& window) {
    InputState state;

    sf::Event event;
    while (window.pollEvent(event)) {
        switch (event.type) {
            case sf::Event::Closed:
                state.quitRequested = true;
                break;

            case sf::Event::MouseButtonPressed:
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2i clickPos(event.mouseButton.x, event.mouseButton.y);

                    // Check plant cards first
                    bool hitCard = false;
                    for (int i = 0; i < static_cast<int>(PlantType::Count); ++i) {
                        if (isInCard(i, clickPos)) {
                            state.plantCardClicked[i] = true;
                            hitCard = true;
                            break;
                        }
                    }

                    // If not a card click, check grid
                    if (!hitCard && Config::isInGridArea(clickPos)) {
                        auto [row, col] = Config::pixelToCell(clickPos);
                        if (row >= 0 && col >= 0) {
                            state.gridClicked = true;
                            state.clickedRow = row;
                            state.clickedCol = col;
                        }
                    }
                }
                else if (event.mouseButton.button == sf::Mouse::Right) {
                    state.rightClicked = true;
                }
                break;

            case sf::Event::KeyPressed:
                // Keyboard shortcuts as alternatives
                switch (event.key.code) {
                    case sf::Keyboard::Escape:
                        state.rightClicked = true;  // treat ESC as cancel
                        break;
                    case sf::Keyboard::Num1:
                        state.plantCardClicked[0] = true;
                        break;
                    case sf::Keyboard::Num2:
                        state.plantCardClicked[1] = true;
                        break;
                    case sf::Keyboard::Num3:
                        state.plantCardClicked[2] = true;
                        break;
                    case sf::Keyboard::Num4:
                        state.plantCardClicked[3] = true;
                        break;
                    case sf::Keyboard::Q:
                        state.rightClicked = true;
                        break;
                    default:
                        break;
                }
                break;

            default:
                break;
        }
    }

    return state;
}

bool InputHandler::isInCard(int index, sf::Vector2i pixel) const {
    float x = Config::CARD_X + index * (Config::CARD_W + Config::CARD_GAP);
    float y = Config::CARD_Y;
    return pixel.x >= x && pixel.x < x + Config::CARD_W
        && pixel.y >= y && pixel.y < y + Config::CARD_H;
}
