//
// Created by Ksavero Woo on 2026/12/4.
//

#ifndef DESKTOP_PET_CXX_EYES_HXX
#define DESKTOP_PET_CXX_EYES_HXX

#include "raylib.h"
#include <optional>
#include <random>

class Eye {

    Vector2 body_position{};
    Vector2 base_offset;
    Vector2 position{};
    Vector2 offset{};
    float offset_length_max{0};

    Vector2 iris_offset{};
    Vector2 iris_base_offset{};
    Vector2 iris_position{};
    float iris_offset_length_max{0};

    std::optional<Vector2> focus{std::nullopt};
    float focusing_time{0};

    // for blinking
    float radius_y;

    float eye_radius_variation{0};

    void looking_to_focus_update();
public:
    static constexpr float EYE_RADIUS = 15.0f;
    Eye(Vector2, std::mt19937&);
    ~Eye() = default;

    void update(Vector2, float);
    void draw() const;

    auto set_focus(Vector2) -> float;
};

#endif //DESKTOP_PET_CXX_EYES_HXX
