//
// Created by 吴 歆韵 on 2026/12/6.
//

#include "mouse.hxx"

Mouse::Mouse(const Vector2 pb) :
    position_base(pb),
    mouse_rect({.x = position_base.x, .y = position_base.y, .width = 15, .height = 20})
{}

void Mouse::update() {
}

void Mouse::draw() const {
    DrawRectangleRounded(mouse_rect, 0.8, 4, WHITE);
    DrawRectangleRoundedLines(mouse_rect, 0.8, 4, GRAY);
}