#pragma once

#include <SFML/Graphics.hpp>
#include "Config.h"
#include "Types.h"

struct InputState {
    bool quitRequested = false;

    // Plant card clicked: index 0..3 maps to PlantType enum order
    bool plantCardClicked[4] = {false};

    // Grid cell clicked
    bool gridClicked = false;
    int  clickedRow = -1;
    int  clickedCol = -1;

    // Right-click (cancel placement)
    bool rightClicked = false;

    void reset() {
        quitRequested = false;
        for (int i = 0; i < 4; ++i) plantCardClicked[i] = false;
        gridClicked = false;
        clickedRow = -1;
        clickedCol = -1;
        rightClicked = false;
    }
};

class InputHandler {
public:
    InputState processEvents(sf::RenderWindow& window);

private:
    bool isInCard(int index, sf::Vector2i pixel) const;
};
