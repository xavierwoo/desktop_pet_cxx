//
// Created by Ksavero Woo on 2026/12/4.
//

#include "eye.hxx"
#include "listener.hxx"
#include "raymath.h"

static constexpr float EYE_RADIUS = 10.0f;
static constexpr float IRIS_RADIUS = 5.0f;
static constexpr float IRIS_MOVING_SPEED = 200.0f;
static constexpr float IRIS_RETURN_SPEED = 20.0f;
static constexpr float MAX_FOCUSING_TIME = 2.0f;

Eye::Eye(const Vector2 bo) :
    base_offset(bo)
{
}

void Eye::update(const Vector2 body_pos) {
    body_position = body_pos;
    position = Vector2Add(body_position, base_offset);

    looking_to_focus();
    iris_position = Vector2Add(position, iris_offset);

    if (focus.has_value()) {
        focusing_time += GetFrameTime();
        if (focusing_time > MAX_FOCUSING_TIME) {
            focusing_time = 0;
            focus = std::nullopt;
        }
    }
}

void Eye::draw() const {
    DrawCircleV(position, EYE_RADIUS, WHITE);
    DrawCircleV(iris_position, IRIS_RADIUS, BLACK);
}

void Eye::set_focus(const Vector2 new_focus) {
    focus = new_focus;
    focusing_time = 0;
    float distance = Vector2Distance(*focus, body_position);
    constexpr float max_length = 500.0f;
    distance = std::clamp(distance, 0.0f, max_length);
    iris_offset_length_max = distance / max_length * (EYE_RADIUS - IRIS_RADIUS);
}

void Eye::looking_to_focus() {
    if (focus.has_value()) {
        const Vector2 direction = Vector2Normalize(Vector2Subtract(*focus, iris_position));

        iris_offset += Vector2Scale(direction, GetFrameTime() * IRIS_MOVING_SPEED);

        if (Vector2Length(iris_offset) > iris_offset_length_max) {
            iris_offset = Vector2Scale(Vector2Normalize(iris_offset), iris_offset_length_max);
        }
    }else {
        const Vector2 direction = Vector2Normalize(Vector2Subtract(position, iris_position));
        iris_offset += Vector2Scale(direction, GetFrameTime() * IRIS_RETURN_SPEED);
    }
}
