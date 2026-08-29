#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include "Context.hpp"

///////////////////////////////////////////////////////////////////////
/// Abstract base class for a presentation slide.
///
/// Each slide has three phases:
///   1. Entering  – called during transition when the slide becomes active.
///   2. Stable    – called when the slide is fully displayed.
///   3. Exiting   – called when the slide is about to be replaced.
///
/// The slide controls the duration of the entering and exiting phases
/// by returning `false` from the respective update functions until
/// it is ready to proceed.
///////////////////////////////////////////////////////////////////////
class Slide {
public:
    virtual ~Slide() = default;

    ///////////////////////////////////////////////////////////////////////
    /// Called every frame during the entry transition.
    /// parame ctx  shared context (font, dimensions, etc.)
    /// \param dt   time elapsed since last frame
    /// \return     `true` when the entry is complete and the slide can
    ///             transition to the stable phase; `false` to keep entering.
    ///////////////////////////////////////////////////////////////////////
    virtual bool onStart_update(Context& ctx, float dt) = 0;

    ///////////////////////////////////////////////////////////////////////
    /// Called every frame when the slide is stable (no transition).
    /// \param ctx  shared context
    /// \param dt   time elapsed since last frame
    ///////////////////////////////////////////////////////////////////////
    virtual void stable_update(Context& ctx, float dt) = 0;

    ///////////////////////////////////////////////////////////////////////
    /// Called every frame during the exit transition.
    /// \param ctx  shared context
    /// \param dt   time elapsed since last frame
    /// \return     `true` when the exit is complete and the slide can be
    ///             removed; `false` to keep exiting.
    ///////////////////////////////////////////////////////////////////////
    virtual bool onExit_update(Context& ctx, float dt) = 0;

    ///////////////////////////////////////////////////////////////////////
    /// Render the slide content.
    /// \param window  target render window
    /// \param ctx     shared context
    /// \param alpha   opacity factor (0.0 – transparent, 1.0 – opaque)
    ///                used for cross‑fading during transitions.
    ///////////////////////////////////////////////////////////////////////
    virtual void draw(sf::RenderWindow& window, const Context& ctx, float alpha) const = 0;
};
