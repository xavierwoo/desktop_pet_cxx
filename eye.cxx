//
// Created by Ksavero Woo on 2026/12/4.
//

#include "eye.hxx"
#include "raymath.h"
#include <algorithm>

static constexpr float IRIS_RADIUS = 5.0f;
static constexpr float MOVING_SPEED = 200.0f;
static constexpr float MAX_FOCUSING_TIME = 0.5f;

Eye::Eye(const Vector2 bo, std::mt19937& rng) :
    base_offset(bo),
    radius_y(EYE_RADIUS)
{
    std::uniform_real_distribution<float> distribution(-3.0f, 3.0f);
    iris_base_offset.x = distribution(rng);
    iris_base_offset.y = distribution(rng);
    eye_radius_variation = distribution(rng);
}

void Eye::update(const Vector2 body_pos, const float ry) {
    body_position = body_pos;
    radius_y = ry;
    looking_to_focus_update();
}

void Eye::draw() const {
    DrawEllipseV(position, EYE_RADIUS + eye_radius_variation, radius_y, WHITE);
    DrawCircleV(iris_position, IRIS_RADIUS, BLACK);
}

auto Eye::set_focus(const Vector2 new_focus) -> float {
    float ret;
    if (focus.has_value()) {
        ret = Vector2Distance(*focus, new_focus);
    }else {
        ret = Vector2Distance(body_position, new_focus);
    }
    focus = new_focus;
    focusing_time = 0;
    float distance = Vector2Distance(*focus, body_position);
    constexpr float max_length = 500.0f;
    distance = std::clamp(distance, 0.0f, max_length);
    offset_length_max = distance / max_length * EYE_RADIUS / 2.0f;
    iris_offset_length_max = distance / max_length * (EYE_RADIUS - IRIS_RADIUS);

    return ret;
}

void Eye::looking_to_focus_update() {
    if (focus.has_value()) {
        const Vector2 direction = Vector2Normalize(Vector2Subtract(*focus, iris_position));

        const Vector2 movement = Vector2Scale(direction, GetFrameTime() * MOVING_SPEED);
        offset = Vector2Add(offset, movement);
        if (Vector2Length(offset) > offset_length_max) {
            offset = Vector2Scale(Vector2Normalize(offset), offset_length_max);
        }

        iris_offset = Vector2Add(iris_offset, movement);
        if (Vector2Length(iris_offset) > iris_offset_length_max) {
            iris_offset = Vector2Scale(Vector2Normalize(iris_offset), iris_offset_length_max);
        }
    }else {
        offset = Vector2Scale(offset, 0.9f);
        iris_offset = Vector2Scale(iris_offset, 0.9f);
    }
    position = Vector2Add(Vector2Add(body_position, base_offset), offset);
    iris_position = Vector2Add(Vector2Add(position, iris_base_offset), iris_offset);

    if (focus.has_value()) {
        focusing_time += GetFrameTime();
        if (focusing_time > MAX_FOCUSING_TIME) {
            focusing_time = 0;
            focus = std::nullopt;
        }
    }
}
