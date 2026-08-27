#pragma once

// ----------------------------------------------------------------------------
// Abstract Slide base class
// ----------------------------------------------------------------------------
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Context.hpp>

#include "Context.hpp"

class Slide {
public:
    virtual ~Slide() = default;
    virtual void onStart(Context& ctx) = 0;
    virtual void onUpdate(Context& ctx, float dt) = 0;
    virtual void onExit(Context& ctx) = 0;
    virtual void draw(sf::RenderWindow& window, const Context& ctx, float alpha) const = 0;
};
