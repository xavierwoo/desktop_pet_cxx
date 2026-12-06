//
// Created by 吴 歆韵 on 2026/12/6.
//

#include "keyboard.hxx"

constexpr float KEY_WIDTH = 8.0f;
constexpr float KEY_HEIGHT = 8.0f;

Keyboard::Keyboard(const Vector2 pb) :
    keyboard_base_rect({pb.x, pb.y,
        (KEY_WIDTH + 2.0f) * 17.0f,
        (KEY_HEIGHT + 2.0f) * 7.0f})

{}

void Keyboard::update() {

}

void Keyboard::draw() const {
    DrawRectangleRounded(keyboard_base_rect, 0.2, 4,WHITE);
    DrawRectangleRoundedLinesEx(keyboard_base_rect, 0.2, 4, 3.0f, GRAY);
}