/*
 * Resources required (place in ./resources/):
 * - Font: "OpenSans-Regular.ttf" from https://fonts.google.com/specimen/Open+Sans
 * (No image needed – all backgrounds are generated with shapes.)
 *
 * Controls:
 * - Left click, Enter, Right Arrow → Next slide
 * - Right click, Left Arrow → Previous slide
 * - Escape to quit
 *
 * Build with C++23 and SFML 3.1.0.
 * Include "src/ui/basicShape.hpp" for shape generation.
 */

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <iostream>
#include <optional>

// ------------------------- include your shape generator -------------------------
#include "context.hpp"
#include "Presentation.hpp"
#include "slide_main.hpp"


// ----------------------------------------------------------------------------
// Main
// ----------------------------------------------------------------------------
int main() {
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(desktop, "DeepSeek Presentation", sf::State::Fullscreen);
    window.setFramerateLimit(60);

    Presentation presentation;
    Context& ctx = presentation.getContext();
    ctx.windowWidth = static_cast<float>(desktop.size.x);
    ctx.windowHeight = static_cast<float>(desktop.size.y);

    // Load font from ./resources/
    if (!ctx.font.openFromFile("./resources/fonts/Noto_Sans/NotoSans-VariableFont_wdth,wght.ttf")) {
        std::cerr << "FileError: resource cant find.\n";
    }

    // Build slides
	slides_main_load(presentation);
	

    presentation.start();

    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        // SFML 3.1.0: pollEvent returns std::optional<Event>
        while (auto optEvent = window.pollEvent()) {
            const sf::Event& event = *optEvent;
            if (auto* closed = event.getIf<sf::Event::Closed>()) {
                window.close();
            } else if (auto* key = event.getIf<sf::Event::KeyPressed>()) {
                if (key->scancode == sf::Keyboard::Scan::Escape)
                    window.close();
            }
            presentation.handleEvent(event);
        }

        presentation.update(dt);
        window.clear();
        presentation.draw(window);
        window.display();
    }

    return 0;
}
