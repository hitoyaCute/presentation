#include "include/helpers.hpp"
#include "include/ui/shapes/basicShape.hpp"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <optional>

// Helper to set text alpha
void setTextAlpha(sf::Text& text, float alpha) {
    sf::Color c = text.getFillColor();
    c.a = static_cast<uint8_t>(255 * alpha);
    text.setFillColor(c);
}

// Helper to draw a textured/gradient background using shapes
void drawBackground(sf::RenderWindow& window, const sf::Color& baseColor,
                    const sf::Sprite* bg_img) {
    // Draw a full-screen rounded rectangle as background (with large corner radius for smoothness)
    sf::Color c = baseColor;
    window.clear(c);
    if (bg_img) window.draw(*bg_img);
}

// Helper to draw a panel (rounded rectangle) behind text
void drawPanel(sf::RenderWindow& window, const sf::FloatRect& textRect,
                    const float alpha, const float radius,
                    const sf::Color& panelColor) {
    constexpr int pannel_res = 64;
    static sf::VertexArray panel(sf::PrimitiveType::TriangleFan, pannel_res);
    sf::Color c = panelColor;
    c.a = static_cast<std::uint8_t>(255 * alpha);
    float pad = 40.f;
    float width = textRect.size.x + 2 * pad;
    float height = textRect.size.y + 2 * pad;
    float x = textRect.position.x - pad;
    float y = textRect.position.y - pad;

    MEU::Shape::CreateRoundedRect(panel, pannel_res, 20.0f, {width, height}, {x, y}, c);
    window.draw(panel);
}
