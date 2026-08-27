#pragma once

#include <memory>
#include <vector>
#include <SFML/Graphics/Font.hpp>

#include "Slide.hpp"
#include "Context.hpp"

// ----------------------------------------------------------------------------
// Presentation manager
// ----------------------------------------------------------------------------
class Presentation {
    std::vector<std::unique_ptr<Slide>> slides;
    size_t currentIndex = 0;
    size_t nextIndex = 0;
    bool transitioning = false;
    float transitionProgress = 0.0f;
    float transitionDuration = 1.0f;
    Context ctx;
    bool started = false;

public:
    Context& getContext() { return ctx; }

    void addSlide(std::unique_ptr<Slide> slide) {
        slides.push_back(std::move(slide));
    }

    void start() {
        if (!slides.empty() && !started) {
            currentIndex = 0;
            slides[0]->onStart(ctx);
            started = true;
        }
    }

    void switchTo(size_t index) {
        if (transitioning || index == currentIndex || index >= slides.size() || !started)
            return;

        if (currentIndex < slides.size())
            slides[currentIndex]->onExit(ctx);
        nextIndex = index;
        slides[nextIndex]->onStart(ctx);
        transitioning = true;
        transitionProgress = 0.0f;
    }

    void next() {
        if (currentIndex + 1 < slides.size())
            switchTo(currentIndex + 1);
    }

    void previous() {
        if (currentIndex > 0)
            switchTo(currentIndex - 1);
    }

    void update(float dt) {
        if (transitioning) {
            transitionProgress += dt / transitionDuration;
            if (transitionProgress >= 1.0f) {
                transitionProgress = 1.0f;
                transitioning = false;
                currentIndex = nextIndex;
            }
        } else {
            if (currentIndex < slides.size())
                slides[currentIndex]->onUpdate(ctx, dt);
        }
    }

    void draw(sf::RenderWindow& window) {
        if (!started) return;

        if (!transitioning) {
            slides[currentIndex]->draw(window, ctx, 1.0f);
        } else {
            slides[currentIndex]->draw(window, ctx, 1.0f - transitionProgress);
            slides[nextIndex]->draw(window, ctx, transitionProgress);
        }
    }

    // SFML 3.1.0 event handling: pollEvent returns std::optional<Event>.
    void handleEvent(const sf::Event& event) {
        if (!started) return;

        // Use std::visit or is/get methods. We'll use is/get.
        if (auto* keyEvent = event.getIf<sf::Event::KeyPressed>()) {
            if (keyEvent->scancode == sf::Keyboard::Scan::Right ||
                keyEvent->scancode == sf::Keyboard::Scan::Enter) {
                next();
            } else if (keyEvent->scancode == sf::Keyboard::Scan::Left) {
                previous();
            }
        } else if (auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseEvent->button == sf::Mouse::Button::Left) {
                next();
            } else if (mouseEvent->button == sf::Mouse::Button::Right) {
                previous();
            }
        }
    }
};
