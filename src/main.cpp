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
    sf::RenderWindow window(desktop, "Presentation", sf::State::Fullscreen);
    window.setFramerateLimit(60);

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
    unsigned int counter = 0;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (( counter++ % 10) == 0) {printf("~%.03f fps\r", 1.f / dt); fflush(stdout);}
        process_event(window, presentation);

        presentation.update(dt);
        window.clear();
        presentation.draw(window);
        window.display();
    }
   
    printf("\n");
    return 0;
}
