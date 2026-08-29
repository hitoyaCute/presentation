#pragma once

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Vector2.hpp>
#include <string_view>



///////////////////////////////////////////////////////////////////////
/// helper function that calculates the center of the bound
///
/// params:
/// bound - the global bound of the object to the local plane
///
/// return the centered position where the pgorin is at top left
///////////////////////////////////////////////////////////////////////
const sf::Vector2f calculateToCenter(const sf::FloatRect bound);

///////////////////////////////////////////////////////////////////////
/// helper to set alpha of a text's fill color
///
/// params:
/// text   - the text object to modify
/// alpha  - alpha value in range 0.0 (fully transparent) to 1.0 (fully opaque)
///////////////////////////////////////////////////////////////////////
void setTextAlpha(sf::Text &text, float alpha);

///////////////////////////////////////////////////////////////////////
/// helper function to draw a solid background color, optionally with
/// a background image sprite drawn on top (the sprite is drawn as-is,
/// not stretched). The window is cleared with the base color first.
///
/// params:
/// window      - target render window
/// baseColor   - fill color used to clear the window
/// bg_img      - optional sprite to draw over the background; if nullptr, only
/// the color is drawn
///////////////////////////////////////////////////////////////////////
void drawBackground(sf::RenderWindow &window,
                    const sf::Color &baseColor = sf::Color(20, 30, 60),
                    const sf::Sprite *bg_img = nullptr);

///////////////////////////////////////////////////////////////////////
/// draw a rounded rectangular panel with the given bounds, corner radius,
/// and fill color. The panel is drawn as a filled rounded rectangle.
///
/// params:
/// window     - target render window
/// bound      - bounding rectangle defining the panel's outer limits
/// radius     - corner radius of the panel's rounded corners
/// panelColor - fill color of the panel
///////////////////////////////////////////////////////////////////////
void drawPanel(sf::RenderTarget &window, const sf::FloatRect &bound,
               const float radius = 20.f,
               const sf::Color &panelColor = sf::Color(30, 40, 80, 200));

struct sfText_info_t {
    // view to the text
    const std::string_view text;
    // position of the text but the origin is the center
    const sf::Vector2f position;
    // what font to use
    const sf::Font& font;
    // size of the font
    const unsigned int font_size = 30;
    // color to fill the text
    const sf::Color fill_color = {0,0,0};
};


///////////////////////////////////////////////////////////////////////
/// draw a text
///
/// params:
/// target - renter target
/// text   - what to draw
///////////////////////////////////////////////////////////////////////
void drawTextCentered(sf::RenderTarget &target, const sfText_info_t text);
