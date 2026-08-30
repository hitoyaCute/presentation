#include "include/SlideSystem/Presentation.hpp"
#include <memory>
// ----------------------------------------------------------------------------
// Public methods
// ----------------------------------------------------------------------------

static bool has_to_draw_next = 0;

Context& Presentation::getContext() {
    return ctx;
}

void Presentation::addSlide(std::unique_ptr<Slide> slide) {
    slides.push_back(std::move(slide));
}

void Presentation::start() {
    if (slides.empty() || started)
        return;
    started = true;
    currentIndex = 0;
    // Begin entry phase for the first slide
    state = State::Entering;
    // onStart_update will be called in the next update loop
}

void Presentation::switchTo(size_t index) {
    if (!started || transitioning() || index == currentIndex || index >= slides.size())
        return;

    // Store target and begin exit of current slide
    nextIndex = index;
    state = State::Exiting;
    // Note: We do NOT call onStart_update on new slide yet.
    // It will be called after exit completes.
}

void Presentation::next() {
    if (currentIndex + 1 < slides.size())
        switchTo(currentIndex + 1);
}

void Presentation::previous() {
    if (currentIndex > 0)
        switchTo(currentIndex - 1);
}

void Presentation::update(float dt) {
    if (!started || slides.empty())
        return;

    switch (state) {
        case State::Idle: {
            // Stable update for current slide
            if (currentIndex < slides.size())
                slides[currentIndex]->stable_update(ctx, dt);
            break;
        }

        case State::Exiting: {
            // Call exit update on current slide
            if (currentIndex < slides.size()) {
                bool done = slides[currentIndex]->onExit_update(ctx, dt);
                has_to_draw_next = done;
                if (done) {
                    // Exit complete – switch to entering new slide
                    state = State::Entering;
                    // (nextIndex is already set)
                }
            }
            break;
        }

        case State::Entering: {
            // Call start update on new slide
            if (nextIndex < slides.size()) {
                bool done = slides[nextIndex]->onStart_update(ctx, dt);
                if (done) {
                    // Entry complete – become stable
                    state = State::Idle;
                    currentIndex = nextIndex;
                }
            }
            break;
        }
    }
}

void Presentation::draw(sf::RenderWindow& window) {
    if (!started || slides.empty())
        return;

    // Always draw the current (stable) slide with full opacity
    // If we are in entering or exiting, we could draw the new slide
    // but since we decided to let slides handle their own animations
    // via internal state, we simply draw the "active" slide.
    // In sequential mode, during exit we still draw the old slide,
    // during enter we draw the new slide.
    // The slide's draw method receives alpha, but we pass 1.0 always.
    // The slide can choose to ignore it or use it.
    if (state == State::Idle || state == State::Exiting) {
        // Draw current slide
        if (currentIndex < slides.size())
            slides[currentIndex]->draw(window, ctx);
        if (has_to_draw_next and nextIndex < slides.size()) {
            has_to_draw_next = 0;
            slides[nextIndex]->draw(window, ctx);
        }
    } else if (state == State::Entering) {
        // Draw the new slide (which is now becoming active)
        if (nextIndex < slides.size())
            slides[nextIndex]->draw(window, ctx);
    }
}

void Presentation::handleEvent(const sf::Event& event) {
    if (!started) return;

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

// ----------------------------------------------------------------------------
// Private helpers (if any)
// ----------------------------------------------------------------------------

bool Presentation::transitioning() const {
    return state != State::Idle;
}

