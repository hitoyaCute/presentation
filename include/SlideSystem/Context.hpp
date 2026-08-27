#pragma once

#include <SFML/Graphics/Font.hpp>

struct Context {
    sf::Font font;
    float windowWidth;
    float windowHeight;
    int activeSlideCount = 0;
};
