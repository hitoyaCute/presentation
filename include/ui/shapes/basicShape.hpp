#pragma once

#include <cstdint>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/VertexArray.hpp>

namespace MEU {
namespace Shape {

///////////////////////////////////////////////////////////////////////
/// modify the passed vertex array to contain circle shape
///
/// params:
/// arr     - where to place circle vertex
/// quality - ammount of vertex
/// radius  - range from the position
/// pos     - where to place the circle, origin is center
/// color   - what color to fill the circle
///////////////////////////////////////////////////////////////////////
void CreateCircle(sf::VertexArray& arr,
                 const uint32_t quality,
                 const float radius,
                 const sf::Vector2f& pos,
                 const sf::Color& color = sf::Color{50,50,50});

///////////////////////////////////////////////////////////////////////
/// modify the passed vertex array to contain a filled rounded rectangle
///
/// params:
/// arr     - where to place the rounded rectangle vertices
/// quality - number of vertices used for each rounded corner (higher = smoother)
/// radius  - corner radius of the rounded rectangle
/// bound   - bounding rectangle defining the outer limits of the shape
/// color   - fill color of the rounded rectangle
///////////////////////////////////////////////////////////////////////
void CreateRoundedRect(sf::VertexArray& arr,
                       const uint32_t quality,
                       const float radius,
                       const sf::FloatRect& bound,
                       const sf::Color& color = sf::Color{255,255,255});

///////////////////////////////////////////////////////////////////////
/// modify the passed vertex array to contain the border (outline) of a
/// rounded rectangle, drawn as a filled strip between an inner and outer
/// rounded rectangle. The border can have different inner and outer colors.
///
/// params:
/// arr         - where to place the border vertices
/// quality     - number of vertices used for each rounded corner (higher = smoother)
/// radius      - corner radius of the inner rounded rectangle (the hole)
/// thickness   - thickness of the border (distance between inner and outer edges)
/// bound       - bounding rectangle defining the inner limits of the border
/// color_inner - color of the inner edge of the border (adjacent to the hole)
/// color_outer - color of the outer edge of the border (adjacent to the bounding rectangle)
///////////////////////////////////////////////////////////////////////
void CreateRoundedRectBorder(sf::VertexArray& arr,
                             const uint32_t quality,
                             const float radius,
                             const float thickness,
                             const sf::FloatRect& bound,
                             const sf::Color& color_inner = sf::Color{50,50,50},
                             const sf::Color& color_outer = sf::Color{});
}; // namespace Shapes
}; // napespace MEU
