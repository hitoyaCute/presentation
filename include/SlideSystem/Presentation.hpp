#pragma once

#include <memory>
#include <vector>
#include <SFML/Graphics/Font.hpp>
#include "Slide.hpp"
#include "Context.hpp"

///////////////////////////////////////////////////////////////////////
/// Presentation manager that orchestrates slide transitions.
///
/// The manager uses a state machine to handle slide lifecycle:
/// - Idle      : no transition, current slide is stable.
/// - Entering  : calling `onStart_update` on the new slide until it returns `true`.
/// - Exiting   : calling `onExit_update` on the old slide until it returns `true`.
///
/// Transitions can be either:
///   * Sequential (exit → enter) – old slide exits fully, then new enters.
///   * Simultaneous (cross‑fade) – both phases run concurrently.
/// The current implementation uses **simultaneous** transitions (common for cross‑fades).
/// To change to sequential, modify the `update` logic.
///////////////////////////////////////////////////////////////////////
class Presentation {
public:
    ///////////////////////////////////////////////////////////////////////
    /// Get the presentation context (font, dimensions, etc.)
    ///////////////////////////////////////////////////////////////////////
    Context& getContext();

    ///////////////////////////////////////////////////////////////////////
    /// Add a slide to the presentation.
    ///////////////////////////////////////////////////////////////////////
    void addSlide(std::unique_ptr<Slide> slide);

    ///////////////////////////////////////////////////////////////////////
    /// Start the presentation from the first slide.
    ///////////////////////////////////////////////////////////////////////
    void start();

    ///////////////////////////////////////////////////////////////////////
    /// Switch to a specific slide index.
    /// Triggers the exit phase on the current slide and the enter phase
    /// on the target slide simultaneously.
    ///////////////////////////////////////////////////////////////////////
    void switchTo(size_t index);

    ///////////////////////////////////////////////////////////////////////
    /// Advance to the next slide.
    ///////////////////////////////////////////////////////////////////////
    void next();

    ///////////////////////////////////////////////////////////////////////
    /// Go to the previous slide.
    ///////////////////////////////////////////////////////////////////////
    void previous();

    ///////////////////////////////////////////////////////////////////////
    /// Update the presentation state each frame.
    /// \param dt  delta time in seconds.
    ///
    /// Depending on the current state, it calls the appropriate update
    /// functions on the slides and checks their return values to advance
    /// the transition.
    ///////////////////////////////////////////////////////////////////////
    void update(float dt);

    ///////////////////////////////////////////////////////////////////////
    /// Render the current slide (or both during transition) to the window.
    /// \param window  target render window.
    ///
    /// During a transition, both the old and new slides are drawn with
    /// interpolated alpha values for a cross‑fade effect.
    ///////////////////////////////////////////////////////////////////////
    void draw(sf::RenderWindow& window);

    ///////////////////////////////////////////////////////////////////////
    /// Handle input events for navigation.
    /// \param event  SFML event.
    ///
    /// Supported controls:
    /// - Left click / Enter / Right arrow → next slide
    /// - Right click / Left arrow → previous slide
    ///////////////////////////////////////////////////////////////////////
    void handleEvent(const sf::Event& event);

private:
    enum class State {
        Idle,       // no transition, stable slide active
        Entering,   // calling onStart_update on target slide
        Exiting,    // calling onExit_update on current slide
    };

    std::vector<std::unique_ptr<Slide>> slides;
    size_t currentIndex = 0;
    size_t nextIndex = 0;
    State state = State::Idle;
    Context ctx;
    bool started = false;

    bool transitioning() const;
};
