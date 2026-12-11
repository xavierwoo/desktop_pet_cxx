//
// Created by Ksavero on 2026/12/6.
//

#include "limb.hxx"

#include <assert.h>

#include "raymath.h"
#include <cmath>
#include <print>
#include <algorithm>
using std::print;

constexpr float LIMB_MOVING_SPEED = 20.0f;
constexpr float FINGER_LENGTH = 10.0f;

Limb::Limb(const Vector2 body, const Vector2 paw, const float bd):
    anker_base(body), paw_base(paw), bend_direction(bd)
{}

void Limb::update(const Vector2 body_position) {
    arm_points[0] = Vector2Add(body_position, anker_base);
    paw_update(body_position);
    calculate_elbow();
    calculate_finger_points();
}

void Limb::draw() const {
    constexpr auto outline_color = Color{120, 120, 120, 120};

    DrawSplineBezierQuadratic(arm_points, 3, 5.0f, outline_color);
    DrawSplineBezierQuadratic(arm_points, 3, 3.0f, BLACK);

    for (const Vector2 finger : finger_points) {
        DrawLineEx(arm_points[2], finger, 3.0f, outline_color);
        DrawLineEx(arm_points[2], finger, 2.0f, BLACK);
    }
}

void Limb::calculate_elbow() {
    const auto [x, y] = Vector2Subtract(arm_points[0], arm_points[2]);
    const Vector2 perpendicular = Vector2Normalize({.x = -y, .y = x});
    const Vector2 mid = Vector2Scale(Vector2Add(arm_points[0], arm_points[2]), 0.5f);
    const float distance = bend_direction * std::clamp(std::fabsf(arm_points[2].x - arm_points[0].x), 0.0f, 50.0f);

    arm_points[1] = Vector2Add(mid, Vector2Scale(perpendicular, distance));
}

void Limb::set_mouse_target(const Vector2 t) {
    assert(!key_target.has_value());
    mouse_target = t;
}

void Limb::paw_update(const Vector2 body_position) {
    if (std::isnan(paw_offset.x)) {
        paw_offset = {.x = 0.0f, .y = 0.0f};
    }
    const Vector2 paw_idle_pos = Vector2Add(body_position, paw_base);
    const Vector2 current_paw = Vector2Add(paw_idle_pos, paw_offset);
    Vector2 movement;
    assert(!(mouse_target.has_value() && key_target.has_value())); // There must be only one target
    if (mouse_target.has_value()) {
        movement = calc_paw_movement(current_paw, *mouse_target);
    }else if (key_target.has_value()) {
        movement = calc_paw_movement(current_paw, *key_target);
    }else {
        movement = calc_paw_movement(current_paw, paw_idle_pos);
    }

    paw_offset = Vector2Add(paw_offset, movement);
    arm_points[2] = Vector2Add(paw_idle_pos, paw_offset);

    mouse_idle_update(movement);
}

void Limb::mouse_idle_update(const Vector2 movement) {
    if (! mouse_target.has_value()) {return;}
    if (movement.x == 0.0f && movement.y == 0.0f && ! is_pressing_mouse) {
        mouse_idle_timer += GetFrameTime();
    }else {
        mouse_idle_timer = 0.0f;
    }

    if (mouse_idle_timer >= 0.5f) {
        mouse_target = std::nullopt;
    }
}

auto Limb::calc_paw_movement(const Vector2 curr, const Vector2 tar) -> Vector2 {
    const float distance = Vector2Distance(curr, tar);
    if (distance > 0.1f) {
        const Vector2 direction = Vector2Normalize(Vector2Subtract(tar, curr));
        return Vector2Scale(direction, GetFrameTime() * LIMB_MOVING_SPEED * distance);
    }
    return Vector2Zero();
}

void Limb::set_key_target(const Vector2 t) {
    assert(!mouse_target.has_value());
    key_target = t;
}

void Limb::clear_key_target() {
    key_target = std::nullopt;
}

void Limb::calculate_finger_points() {
    const Vector2 direction1 = Vector2Normalize(Vector2Subtract(arm_points[2], arm_points[1]));
    const Vector2 direction2 = Vector2Rotate(direction1, PI/5.0f);
    const Vector2 direction3 = Vector2Rotate(direction1, -PI/5.0f);

    finger_points[0] = Vector2Add(arm_points[2], Vector2Scale(direction1, FINGER_LENGTH));
    finger_points[1] = Vector2Add(arm_points[2], Vector2Scale(direction2, FINGER_LENGTH));
    finger_points[2] = Vector2Add(arm_points[2], Vector2Scale(direction3, FINGER_LENGTH));
}
