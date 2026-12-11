//
// Created by Ksavero on 2026/12/6.
//

#include "mouse.hxx"
#include "raymath.h"
#include <cmath>
#include "print"



constexpr float MOUSE_WIDTH = 15.0f;
constexpr float MOUSE_HEIGHT = 20.0f;
constexpr float BUTTON_WIDTH = 7.0f;
constexpr float BUTTON_HEIGHT = 7.0f;

constexpr float LEFT_BUTTON_OFFSET_X = 7.0f;
constexpr float LEFT_BUTTON_OFFSET_Y = 12.0f;
constexpr float RIGHT_BUTTON_OFFSET_X = 1.0f;
constexpr float RIGHT_BUTTON_OFFSET_Y = 12.0f;

Mouse::Mouse(const Vector2 pb) :
    position_base(pb),
    mouse_rect({.x = position_base.x, .y = position_base.y, .width = MOUSE_WIDTH, .height = MOUSE_HEIGHT}),
    left_button_rect({
        .x = position_base.x + LEFT_BUTTON_OFFSET_X,
        .y = position_base.y + LEFT_BUTTON_OFFSET_Y,
        .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT}),
    right_button_rect({
        .x = position_base.x + RIGHT_BUTTON_OFFSET_X,
        .y = position_base.y + RIGHT_BUTTON_OFFSET_Y,
        .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT})
{}

void Mouse::update() {
    if (std::isnan(mouse_rect.x)) {
        mouse_rect.x = position_base.x;
        mouse_rect.y = position_base.y;
        TraceLog(LOG_INFO, "Reset mouse position");
    }
    if (target.has_value()) {
        const Vector2 curr_pos = {mouse_rect.x, mouse_rect.y};
        const float distance = Vector2Distance(*target, curr_pos);
        if (distance > 0.1f) {
            const Vector2 direction = Vector2Subtract(*target, curr_pos);
            const Vector2 movement = Vector2Scale(direction, GetFrameTime() * distance);
            mouse_rect.x += movement.x;
            mouse_rect.y += movement.y;
            left_button_rect.x += movement.x;
            left_button_rect.y += movement.y;
            right_button_rect.x += movement.x;
            right_button_rect.y += movement.y;
        }
    }
}

void Mouse::draw() const {
    DrawRectangleRounded(mouse_rect, 0.8, 4, WHITE);
    DrawRectangleRoundedLinesEx(mouse_rect, 0.8, 4, 3, GRAY);

    if (pressing_left) {
        DrawRectangleRounded(left_button_rect, 0.8, 4, GRAY);
    }
    if (pressing_right) {
        DrawRectangleRounded(right_button_rect, 0.8, 4, GRAY);
    }
}

auto Mouse::get_position() const -> Vector2 {
    return {mouse_rect.x + MOUSE_WIDTH / 2.0f , mouse_rect.y };
}

void Mouse::set_target(const Vector2 offset) {
    target = Vector2Add(position_base, offset);
}

void Mouse::press_left() {
    pressing_left = true;
}

void Mouse::release_left() {
    pressing_left = false;
}

void Mouse::press_right() {
    pressing_right = true;
}

void Mouse::release_right() {
    pressing_right = false;
}
