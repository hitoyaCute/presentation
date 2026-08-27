#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>

///////////////////////////////////////////////////////////////////////
/// helper to set aplha of a text
///
/// params:
/// text   the text objec
/// alpha  aplha value 0.0-1.0
///////////////////////////////////////////////////////////////////////
void setTextAlpha(sf::Text &text, float alpha);


///////////////////////////////////////////////////////////////////////
/// helper functiomn to draw background color
///
/// params:
/// window      - window where to draw
/// ctx         - context settings
/// baseColor   - 
///////////////////////////////////////////////////////////////////////
void drawBackground(sf::RenderWindow& window,
                    const sf::Color& baseColor = sf::Color(20, 30, 60),
                    const sf::Sprite* bg_img = nullptr);
void drawPanel(sf::RenderWindow& window, const sf::FloatRect& textRect,
                    const float alpha, const float radius = 20.f,
                    const sf::Color& panelColor = sf::Color(30, 40, 80, 200));



