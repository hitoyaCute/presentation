#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Angle.hpp>
#include <memory>
#include <cstdint>
#include <array>

#include "include/SlideSystem/Slide.hpp"
#include "include/slide_loader.hpp"
#include "include/helpers.hpp"

// ----------------------------------------------------------------------------
// Slide: Introduction with animated motors, actuators and wheels
// ----------------------------------------------------------------------------
class Introduction : public Slide {
private:
    // Animated components
    sf::CircleShape motorBody;
    sf::RectangleShape motorShaft;
    
    sf::RectangleShape actuatorBase;
    sf::RectangleShape actuatorPiston;
    
    sf::CircleShape wheelBody;
    std::array<sf::RectangleShape, 8> wheelSpokes;  // 8 spokes

    // Positions (computed once)
    sf::Vector2f motorPos;
    sf::Vector2f actuatorPos;
    sf::Vector2f wheelPos;

    bool initialized = false;
    float time = 0.f;

    // Helper to apply alpha to a drawable's color
    template<typename T>
    void applyAlpha(T& shape, float alpha) const {
        sf::Color col = shape.getFillColor();
        col.a = static_cast<std::uint8_t>(255 * alpha);
        shape.setFillColor(col);
        // If it has outline
        if constexpr (std::is_same_v<T, sf::CircleShape>) {
            sf::Color outline = shape.getOutlineColor();
            outline.a = static_cast<std::uint8_t>(255 * alpha);
            shape.setOutlineColor(outline);
        }
    }

public:
    Introduction() {
        // --- Motor ---
        motorBody.setRadius(60.f);
        motorBody.setFillColor(sf::Color(100, 120, 200));
        motorBody.setOrigin({60.f, 60.f});

        motorShaft.setSize({80.f, 8.f});
        motorShaft.setFillColor(sf::Color(200, 180, 50));
        motorShaft.setOrigin({0.f, 4.f});

        // --- Actuator ---
        actuatorBase.setSize({120.f, 40.f});
        actuatorBase.setFillColor(sf::Color(80, 160, 120));
        actuatorBase.setOrigin({60.f, 20.f});

        actuatorPiston.setSize({60.f, 20.f});
        actuatorPiston.setFillColor(sf::Color(220, 100, 80));
        actuatorPiston.setOrigin({30.f, 10.f});

        // --- Wheel ---
        wheelBody.setRadius(70.f);
        wheelBody.setFillColor(sf::Color(60, 60, 80));
        wheelBody.setOutlineThickness(4.f);
        wheelBody.setOutlineColor(sf::Color(180, 180, 200));
        wheelBody.setOrigin({70.f, 70.f});

        for (int i = 0; i < 8; ++i) {
            wheelSpokes[i].setSize({60.f, 4.f});
            wheelSpokes[i].setFillColor(sf::Color(160, 160, 180));
            wheelSpokes[i].setOrigin({0.f, 2.f});
            wheelSpokes[i].setRotation(sf::degrees(i * 45.f));
        }
    }

    bool onStart_update(Context &, float) override {
        // No entry animation
        return true;
    }

    bool onExit_update(Context &, float) override {
        // No exit animation
        return true;
    }

    void stable_update(Context &ctx, float dt) override {
        // Initialize positions once
        if (!initialized) {
            float w = ctx.windowWidth, h = ctx.windowHeight;
            float centerX = w / 2.f;
            float yBase = 450.f;

            motorPos = {centerX - 320.f, yBase};
            actuatorPos = {centerX, yBase};
            wheelPos = {centerX + 320.f, yBase};

            motorBody.setPosition(motorPos);
            motorShaft.setPosition(motorPos);

            actuatorBase.setPosition(actuatorPos);
            actuatorPiston.setPosition(actuatorPos);

            wheelBody.setPosition(wheelPos);
            for (auto& spoke : wheelSpokes) {
                spoke.setPosition(wheelPos);
            }

            initialized = true;
        }

        time += dt;

        // Animate motor shaft rotation (120° per second)
        motorShaft.setRotation(sf::degrees(std::fmod(time * 180.f, 360.f)));

        // Animate actuator piston: move up/down (range ±40)
        float pistonOffset = 40.f * std::sin(time * 1.5f);
        actuatorPiston.setPosition({actuatorPos.x, actuatorPos.y + pistonOffset});

        // Animate wheel spokes rotation (60° per second)
        float angle = std::fmod(time * 30.f, 360.f);
        for (size_t i = 0; i < 8; ++i) {
            wheelSpokes[i].setRotation(sf::degrees(i * 45.f + angle));
        }
    }

    void draw(sf::RenderWindow &window, const Context &ctx, float alpha) const override {
        // --- Background ---
        drawBackground(window, sf::Color(15, 20, 30), nullptr);

        // --- Title (centered, top) ---
        sfText_info_t titleInfo = {
            .text = "Motors, Actuators and Wheels",
            .position = {ctx.windowWidth / 2.f, 140.f},
            .font = ctx.font,
            .font_size = 60,
            .fill_color = sf::Color(220, 230, 255, static_cast<std::uint8_t>(255 * alpha))
        };
        drawTextCentered(window, titleInfo);

        // --- Names (centered, below title) ---
        const std::array<std::string, 3> names = {"John Doe", "Jane Smith", "Bob Johnson"};
        float yNames = 220.f;
        for (int i = 0; i < 3; ++i) {
            sfText_info_t nameInfo = {
                .text = names[i],
                .position = {ctx.windowWidth / 2.f, yNames + i * 40.f},
                .font = ctx.font,
                .font_size = 28,
                .fill_color = sf::Color(180, 200, 220, static_cast<std::uint8_t>(200 * alpha))
            };
            drawTextCentered(window, nameInfo);
        }

        // --- Animated objects with labels ---

        // Helper lambda to draw a shape with alpha
        auto drawShape = [&](auto& shape) {
            auto copy = shape;
            // Apply alpha to fill color
            sf::Color col = copy.getFillColor();
            col.a = static_cast<std::uint8_t>(255 * alpha);
            copy.setFillColor(col);
            // If circle, also outline
            if constexpr (std::is_same_v<std::decay_t<decltype(shape)>, sf::CircleShape>) {
                sf::Color outline = copy.getOutlineColor();
                outline.a = static_cast<std::uint8_t>(255 * alpha);
                copy.setOutlineColor(outline);
            }
            window.draw(copy);
        };

        // Motor
        drawShape(motorBody);
        drawShape(motorShaft);

        // Actuator
        drawShape(actuatorBase);
        drawShape(actuatorPiston);

        // Wheel
        drawShape(wheelBody);
        for (const auto& spoke : wheelSpokes) {
            drawShape(spoke);
        }
    }
};

// ----------------------------------------------------------------------------
// Slide loader
// ----------------------------------------------------------------------------
void load_slides(Presentation &presentation) {
    presentation.addSlide(std::make_unique<Introduction>());
}
