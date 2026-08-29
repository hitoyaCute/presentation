#include <SFML/Graphics.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>
#include <optional>

// ------------------------- include your shape generator -------------------------
#include "include/SlideSystem/Presentation.hpp"

#include "include/slide_loader.hpp"
#include "lib/C++_LIBS/path_tools.hpp"


void process_event(sf::RenderWindow& window, Presentation& presentation) {
    while (const auto event = window.pollEvent()) {
            if (auto* closed = event->getIf<sf::Event::Closed>()) {
                window.close();
            } else if (auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->scancode == sf::Keyboard::Scan::Escape)
                    window.close();
            }
            presentation.handleEvent(*event);
        }
}

// ----------------------------------------------------------------------------
// Main
// ----------------------------------------------------------------------------
int main() {
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(desktop, "DeepSeek Presentation", sf::State::Fullscreen);
    // window.setFramerateLimit(60);

    Presentation presentation;
    Context& ctx = presentation.getContext();
    ctx.windowWidth = static_cast<float>(desktop.size.x);
    ctx.windowHeight = static_cast<float>(desktop.size.y);

    if (!ctx.font.openFromFile(get_exe_path().parent_path() / "resources/fonts/Noto_Sans/NotoSans-VariableFont_wdth,wght.ttf")) {
        std::cerr << "FileError: resource cant find.\n";
    }

    // Build slides
    load_slides(presentation);
    
    presentation.start();

    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        printf("%f\n", 1.f / dt);
        process_event(window, presentation);
        

        window.clear();
        presentation.update(dt);
        presentation.draw(window);
        window.display();
    }

    return 0;
}
