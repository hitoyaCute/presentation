#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <iterator>
#include <memory>
#include <cmath>
#include <cstdint>
#include <array>

#include "include/ui/shapes/basicShape.hpp"
#include "lib/C++_LIBS/Interpolated/Interpolated.hpp"
#include "include/SlideSystem/Context.hpp"
#include "include/SlideSystem/Slide.hpp"
#include "include/slide_loader.hpp"
#include "include/helpers.hpp"

// dark              #0f141e
constexpr sf::Color color_bg(15, 20, 30);
// darkest           #0d1b2a
constexpr sf::Color color_0{0x0d1b2aff};
// darker            #1b263b
constexpr sf::Color color_1{0x1b263bff};
// dark              #415a77
constexpr sf::Color color_2{0x415a77ff};
// gray-like         #778da9
constexpr sf::Color color_3{0x778da9ff};
// light *literally  #e0e1dd
constexpr sf::Color color_4{0xe0e1ddff};

#define presentor0 "Pintang, John Patrick"
#define presentor1 "Santos, Julian Cedric D."
#define presentor2 "Policarpio, Romily"


class Introduction : public Slide {
public:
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

    // text
    sf::Text names;
    sf::Text motor_text, text_between_motor_actuator, actuator_text, text_between_actuator_wheel, wheel_text;

    double time = 0.f;

    // exit animation                              vert per corner   num of corner   outer and inner corner       extra to close it
    Interpolation::Interpolated<sf::Vector2f> global_pos;
    bool exiting = 0;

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

    Introduction(const Context& ctx, std::array<sf::Text*, 5>& text_ref):
        motor_text{                 ctx.font, "Motor",    60},
        text_between_motor_actuator{ctx.font, ", ",       60},
        actuator_text{              ctx.font, "Actuator", 60},
        text_between_actuator_wheel{ctx.font, " and ",    60},
        wheel_text{                 ctx.font, "Wheel",    60},
        names{                      ctx.font,  presentor0"\n"
                                               presentor1"\n"
                                               presentor2,28} {
        
        // --- Title (centered, top) ---title_after_motor{ctx.font, "Motors, Actuators and Wheels", 60}
        text_ref = {&motor_text, &text_between_motor_actuator, &actuator_text, &text_between_actuator_wheel, &wheel_text};
        
        float total_width = 0;
        for (int i = 0; i < 5; i++) {
            text_ref[i]->setFillColor(color_4);
            total_width += text_ref[i]->getGlobalBounds().size.x;
        }
        
        global_pos = {{(ctx.windowWidth / 2.f) - (total_width / 2.f),140.f - motor_text.getGlobalBounds().size.y}, 1.4};

        const float text_y_pos = sf::Vector2f{global_pos}.y;
        motor_text.setPosition(global_pos);
        // motor_text.setPosition({0,0});
        for (int i = 0; i < 5; i++) {
            // hope this works
            if (i != 0)
                text_ref[i]->setPosition({text_ref[i - 1]->getGlobalBounds().position.x + text_ref[i - 1]->getGlobalBounds().size.x, text_y_pos});
        }
        
        // --- Names (centered, below title) ---
        names.setLineAlignment(sf::Text::LineAlignment::Center);
        names.setFillColor(color_4 * color_3);
        names.setOrigin(names.getGlobalBounds().getCenter());
        names.setPosition({ctx.windowWidth / 2.f, 220.f});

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
        actuatorBase.setRotation(sf::degrees(90));

        actuatorPiston.setSize({60.f, 20.f});
        actuatorPiston.setFillColor(sf::Color(220, 100, 80));
        actuatorPiston.setOrigin({30.f, 10.f});
        actuatorPiston.setRotation(sf::degrees(90));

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
    }

    bool onStart_update(Context& ctx, float dt) override {
        time = dt;
        // --- Title (centered, top) ---title_after_motor{ctx.font, "Motors, Actuators and Wheels", 60}
        std::array<sf::Text*, 5> text_ref = {&motor_text, &text_between_motor_actuator, &actuator_text, &text_between_actuator_wheel, &wheel_text};
        
        float total_width = 0;
        for (int i = 0; i < 5; i++) {
            text_ref[i]->setFillColor(color_4);
            total_width += text_ref[i]->getGlobalBounds().size.x;
        }
        
        global_pos = {{(ctx.windowWidth / 2.f) - (total_width / 2.f),140.f - motor_text.getGlobalBounds().size.y}, 1.4, Interpolation::Easing::easeOutExponential};

        const float text_y_pos = sf::Vector2f{global_pos}.y;
        motor_text.setPosition(global_pos);
        // motor_text.setPosition({0,0});
        for (int i = 0; i < 5; i++) {
            // hope this works
            if (i != 0)
                text_ref[i]->setPosition({text_ref[i - 1]->getGlobalBounds().position.x + text_ref[i - 1]->getGlobalBounds().size.x, text_y_pos});
        }
        // --- Names (centered, below title) ---
        names.setFillColor(color_4 * color_3);

        // --- Motor ---
        motorBody.setFillColor(sf::Color(100, 120, 200));

        motorShaft.setFillColor(sf::Color(200, 180, 50));

        // --- Actuator ---
        actuatorBase.setFillColor(sf::Color(80, 160, 120));

        actuatorPiston.setFillColor(sf::Color(220, 100, 80));

        // --- Wheel ---
        wheelBody.setFillColor(sf::Color(60, 60, 80));
        wheelBody.setOutlineColor(sf::Color(180, 180, 200));

        for (int i = 0; i < 8; ++i) {
            wheelSpokes[i].setFillColor(sf::Color(160, 160, 180));
        }
        stable_update(ctx,dt);
        return true;
    }

    bool onExit_update(Context& ctx, float dt) override {
        stable_update(ctx, dt);
        if (!exiting) {
            exiting = 1;
            global_pos = sf::Vector2f{25,30};
        }

        // --- Title (centered, top) ---title_after_motor{ctx.font, "Motors, Actuators and Wheels", 60}
        std::array<sf::Text*, 5> text_ref = {&motor_text, &text_between_motor_actuator, &actuator_text, &text_between_actuator_wheel, &wheel_text};
        
        float total_width = 0;
        for (int i = 0; i < 5; i++) {
            total_width += text_ref[i]->getGlobalBounds().size.x;
        }
        

        const float text_y_pos = sf::Vector2f{global_pos}.y;
        motor_text.setPosition(global_pos);
        for (int i = 0; i < 5; i++) {
            // hope this works
            if (i != 0)
                text_ref[i]->setPosition({text_ref[i - 1]->getGlobalBounds().position.x + text_ref[i - 1]->getGlobalBounds().size.x, text_y_pos});
        }
        
        const float progress_n = 1 - Interpolation::EasingFunc::easeOutExponential(global_pos.getElapsedSec() / 1.4f);

        // make the elements transparent
        // --- Names (centered, below title) ---
        auto name_col = color_4 * color_3;
        names.setFillColor(sf::Color{name_col.r,name_col.g,name_col.b, uint8_t(255 * progress_n)});

        // --- Motor ---
        motorBody.setFillColor(sf::Color(100, 120, 200, uint8_t(255 * progress_n)));

        motorShaft.setFillColor(sf::Color(200, 180, 50, uint8_t(255 * progress_n)));

        // --- Actuator ---
        actuatorBase.setFillColor(sf::Color(80, 160, 120, uint8_t(255 * progress_n)));

        actuatorPiston.setFillColor(sf::Color(220, 100, 80, uint8_t(255 * progress_n)));

        // --- Wheel ---
        wheelBody.setFillColor(sf::Color(60, 60, 80, uint8_t(255 * progress_n)));
        wheelBody.setOutlineColor(sf::Color(180, 180, 200, uint8_t(255 * progress_n)));

        for (int i = 0; i < 8; ++i) {
            wheelSpokes[i].setFillColor(sf::Color(160, 160, 180, uint8_t(255 * progress_n)));
        }

        if (sf::Vector2f{global_pos} == sf::Vector2f{25,30}) {
            exiting = 0;
            return true;
        }
        return false;
    }

    void stable_update(Context &ctx, float dt) override {
        time += dt;

        // Animate motor shaft rotation (120° per second)
        motorShaft.setRotation(sf::degrees(std::fmod(time * 240.f, 360.f)));

        // Animate actuator piston: move up/down (range ±40)
        float pistonOffset = 80.f * std::sin(time * 1.5f);
        actuatorPiston.setPosition({actuatorPos.x, actuatorPos.y + pistonOffset});

        // Animate wheel spokes rotation (60° per second)
        float angle = std::fmod(time * 60.f, 360.f);
        for (size_t i = 0; i < 8; ++i) {
            wheelSpokes[i].setRotation(sf::degrees(i * 45.f + angle));
        }
    }

    void draw(sf::RenderWindow &window, const Context &ctx) const override {
        // --- Background ---
        drawBackground(window, color_bg, nullptr);

        window.draw(motor_text); window.draw(text_between_motor_actuator);
        window.draw(actuator_text); window.draw(text_between_actuator_wheel); window.draw(wheel_text);
        window.draw(names);

        // --- Animated objects with labels ---
        // Motor
        window.draw(motorBody);
        window.draw(motorShaft);

        // Actuator
        window.draw(actuatorPiston);
        window.draw(actuatorBase);

        // Wheel
        window.draw(wheelBody);
        for (const auto& spoke : wheelSpokes) {
            window.draw(spoke);
        }
    }
};
class WhatIsAMotor:public Slide {
public:
    sf::Text title, mark;
    std::array<sf::Text*, 5>& text_ref;

    // animation
    Interpolation::Interpolated<sf::Vector2f> motor_text_pos;
    Interpolation::Interpolated<sf::Vector2f> global_text_pos;
    Interpolation::Interpolated<sf::Vector2f> text_ref_pos;

    float anim_progress = 0;

    WhatIsAMotor(Context& ctx, std::array<sf::Text*, 5> texts):text_ref{texts},title{ctx.font, "What is a ", 60}, mark{ctx.font, "?", 60} {


        text_ref_pos = {{25,30}, 1.4, Interpolation::Easing::easeOutExponential};
        global_text_pos = {{25,30}, 1.4, Interpolation::Easing::easeOutExponential};
        motor_text_pos  = {texts[0]->getGlobalBounds().position, 1.4, Interpolation::Easing::easeOutExponential};

        title.setFillColor(color_4); mark.setFillColor(color_4); text_ref[0]->setFillColor(color_4);

        onStart_update(ctx, 0.001);
    }
    bool onStart_update(Context& ctx,float dt) override {
        stable_update(ctx,dt);
        if (anim_progress == 0) {
            
            
        }

        float total_width = 0;
        total_width += title.getGlobalBounds().size.x + mark.getGlobalBounds().size.x + text_ref[0]->getGlobalBounds().size.x;

        const float text_y_pos = sf::Vector2f{global_text_pos}.y;
        title.setPosition(global_text_pos);
        text_ref[0]->setPosition(motor_text_pos);

        return true;
    }
    bool onExit_update(Context& ctx, float dt) override {
        stable_update(ctx,dt);
        return true;
    }
    void stable_update(Context&,float)override{}
    void draw(sf::RenderWindow&window,const Context&ctx)const override {
        drawBackground(window,color_bg);

        window.draw(title);
    }
};
class BrushedDCMotor:public Slide {
public:
    sf::Text title, desc;

    std::array<sf::Text*, 5>& texts_ref;

    // exit animation    float border_progress = 0;

    BrushedDCMotor(Context& ctx, std::array<sf::Text*, 5> texts):texts_ref{texts},title{ctx.font, "Brushed DC Motors", 60},desc{ctx.font, "Shunt\nSeries\nCompound", 40} {
        // --- Title (centered, top) ---
        title.setLineAlignment(sf::Text::LineAlignment::Left);
        title.setFillColor(color_4);
        title.setOrigin({0,0});
        title.setPosition({25,30});

        desc.setLineAlignment(sf::Text::LineAlignment::Left);
        desc.setFillColor(color_3);
        desc.setOrigin({0,0});
        const auto title_bound = title.getGlobalBounds();
        desc.setPosition({25, 25 + title_bound.size.y + title_bound.position.y});

        onStart_update(ctx, 0.001);
    }
    bool onStart_update(Context& ctx,float dt) override {
        stable_update(ctx,dt);

        // exit when progress is done
        return true;
    }
    bool onExit_update(Context& ctx, float dt) override {
        stable_update(ctx,dt);

        return true;
    }
    void stable_update(Context&,float)override{}
    void draw(sf::RenderWindow&window,const Context&ctx)const override {
        drawBackground(window,color_bg);

        window.draw(desc);
    }
};


class Closing_Opening_anim:public Slide {
public:
    sf::Text title, desc;

    // exit animation                              vert per corner   num of corner   outer and inner corner       extra to close it
    static constexpr unsigned int border_quality = 16               * 4             * 2                           + 2;
    sf::VertexArray border {sf::PrimitiveType::TriangleStrip, border_quality};

    float border_progress = 0;

    Closing_Opening_anim(Context& ctx):title{ctx.font, "Brushed DC Motors", 60},desc{ctx.font, "Shunt\nSeries\nCompound", 40} {
        // --- Title (centered, top) ---
        title.setLineAlignment(sf::Text::LineAlignment::Left);
        title.setFillColor(color_4);
        title.setOrigin({0,0});
        title.setPosition({25,30});

        desc.setLineAlignment(sf::Text::LineAlignment::Left);
        desc.setFillColor(color_3);
        desc.setOrigin({0,0});
        const auto title_bound = title.getGlobalBounds();
        desc.setPosition({25, 25 + title_bound.size.y + title_bound.position.y});

        onStart_update(ctx, 0.001);
    }
    bool onStart_update(Context& ctx,float dt) override {
        stable_update(ctx,dt);

        constexpr float duration = 0.8;

        const double progress_normal = Interpolation::EasingFunc::easeInExponential(border_progress / duration);
        border_progress += dt;


        const sf::Vector2f top_left        = {
            (float)std::lerp(-10, 0, progress_normal),
            (float)std::lerp(-10, 0, progress_normal)};

        const sf::Vector2f bottom_right    = {
            (float)std::lerp(0, ctx.windowWidth  + 10, progress_normal),
            (float)std::lerp(0, ctx.windowHeight + 10, progress_normal)};
        const sf::FloatRect inner_box_bound = {top_left, bottom_right - top_left};
        
        constexpr float outside_left = -90000.f;
        const     float thickness = top_left.x - outside_left;
        //                             vert array,   vert count ,        corner radius            , border thikcness, pos and size   , inner  , outer color
        MEU::Shape::CreateRoundedRectBorder(border, border_quality, inner_box_bound.size.x / 4.f, thickness       , inner_box_bound, color_0, color_0);

        // exit when progress is done
        if (border_progress >= duration) {
            border_progress = 0;
            border.clear();
            border.resize(border_quality);
            return true;
        }
        return false;
    }
    bool onExit_update(Context& ctx, float dt) override {
        stable_update(ctx,dt);

        constexpr float duration = 1.3;

        const double progress_normal = Interpolation::EasingFunc::easeOutExponential(border_progress / duration);
        border_progress += dt;


        const sf::Vector2f top_left        = {
            (float)std::lerp(-10, ctx.windowWidth + 10, progress_normal),
            (float)std::lerp(-10, ctx.windowHeight + 10, progress_normal)};

        const sf::Vector2f bottom_right    = {
            (float)std::lerp(ctx.windowWidth  + 10, ctx.windowWidth, progress_normal),
            (float)std::lerp(ctx.windowHeight + 10, ctx.windowHeight, progress_normal)};
        const sf::FloatRect inner_box_bound = {top_left, bottom_right - top_left};
        
        constexpr float outside_left = -900.f;
        const     float thickness = top_left.x - outside_left;
        //                             vert array,   vert count ,        corner radius            , border thikcness, pos and size   , inner  , outer color
        MEU::Shape::CreateRoundedRectBorder(border, border_quality, inner_box_bound.size.x / 4.f, thickness       , inner_box_bound, color_0, color_0);

        // exit when progress is done
        if (border_progress >= duration) {
            border_progress = 0;
            border.clear();
            border.resize(border_quality);
            return true;
        }
        return false;
    }
    void stable_update(Context&,float)override{}
    void draw(sf::RenderWindow&window,const Context&ctx)const override {
        drawBackground(window,color_bg);

        window.draw(title);
        window.draw(desc);

        window.draw(border);
    }
};
class BlankSLide:public Slide{public:BlankSLide(){}bool onStart_update(Context&,float)override{return true;};bool onExit_update(Context&,float)override{return true;}void stable_update(Context&,float)override{}void draw(sf::RenderWindow&window,const Context&ctx)const override{drawBackground(window,color_0);}};
// ----------------------------------------------------------------------------
// Slide loader
// ----------------------------------------------------------------------------
void load_slides(Presentation &presentation) {
    std::array<sf::Text*, 5> texts;
    //////////// PATRIK ///////////// 
    presentation.addSlide(std::make_unique<Introduction>(presentation.getContext(), texts));
    presentation.addSlide(std::make_unique<WhatIsAMotor>(presentation.getContext(), texts));
    presentation.addSlide(std::make_unique<BrushedDCMotor>(presentation.getContext(), texts));
    
    //////////// ME //////////////

    /////////// ROMILY //////////////
    


    ////// empty
    presentation.addSlide(std::make_unique<BlankSLide>());
}
