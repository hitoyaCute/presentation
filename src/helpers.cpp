#include "include/helpers.hpp"
#include "include/ui/shapes/basicShape.hpp"


#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>


const sf::Vector2f calculateToCenter(const sf::FloatRect bound) {
    return bound.position - (bound.size / 2.f);
}


// Helper to set text alpha
void setTextAlpha(sf::Text &text, float alpha) {
    sf::Color c = text.getFillColor();
    c.a = static_cast<uint8_t>(255 * alpha);
    text.setFillColor(c);
}

// Helper to draw a textured/gradient background using shapes
void drawBackground(sf::RenderWindow &window, const sf::Color &baseColor,
                    const sf::Sprite *bg_img) {
    // Draw a full-screen rounded rectangle as background (with large corner
    // radius for smoothness)
    sf::RectangleShape rect{(sf::Vector2f)window.getSize()};
    rect.setFillColor(baseColor);
    window.draw(rect);
    if (bg_img)
        window.draw(*bg_img);
}

// Helper to draw a panel (rounded rectangle) behind text
void drawPanel(sf::RenderTarget &window, const sf::FloatRect &bound,
               const float radius, const sf::Color &panelColor) {
    constexpr int pannel_res = 64;
    static sf::VertexArray panel(sf::PrimitiveType::TriangleFan, pannel_res);

    MEU::Shape::CreateRoundedRect(panel, pannel_res, 20.0f, bound, panelColor);
    window.draw(panel);
}

void drawTextCentered(sf::RenderTarget &target, const sfText_info_t text) {
    sf::Text text_obj {text.font, text.text, text.font_size};

    // calculate position
    text_obj.setPosition(calculateToCenter({text.position, text_obj.getGlobalBounds().size}));
    target.draw(text_obj);
}
