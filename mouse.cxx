//
// Created by 吴 歆韵 on 2026/12/6.
//

#include "mouse.hxx"
#include "raymath.h"

constexpr float MOUSE_WIDTH = 15.0f;
constexpr float MOUSE_HEIGHT = 20.0f;

Mouse::Mouse(const Vector2 pb) :
    position_base(pb),
    mouse_rect({.x = position_base.x, .y = position_base.y, .width = MOUSE_WIDTH, .height = MOUSE_HEIGHT})
{}

void Mouse::update() {
    if (target.has_value()) {
        const Vector2 curr_pos = {mouse_rect.x, mouse_rect.y};
        const float distance = Vector2Distance(*target, curr_pos);
        if (distance > 0.1f) {
            const Vector2 direction = Vector2Subtract(*target, curr_pos);
            const Vector2 movement = Vector2Scale(direction, GetFrameTime() * distance);
            mouse_rect.x += movement.x;
            mouse_rect.y += movement.y;
        }
    }
}

void Mouse::draw() const {
    DrawRectangleRounded(mouse_rect, 0.8, 4, WHITE);
    DrawRectangleRoundedLines(mouse_rect, 0.8, 4, GRAY);
}

auto Mouse::get_position() const -> Vector2 {
    return {mouse_rect.x + MOUSE_WIDTH / 2.0f , mouse_rect.y + MOUSE_HEIGHT / 2.0f};
}

void Mouse::set_target(const Vector2 offset) {
    target = Vector2Add(position_base, offset);
}
