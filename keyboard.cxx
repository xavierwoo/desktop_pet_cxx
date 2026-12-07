//
// Created by 吴 歆韵 on 2026/12/6.
//

#include "keyboard.hxx"
#include "uiohook.h"
#include <cassert>

constexpr float KEY_WIDTH = 8.0f;
constexpr float KEY_HEIGHT = 8.0f;
constexpr float MARGIN_LEFT = 3.0f;
constexpr float MARGIN_TOP = KEY_HEIGHT / 2.0f;

Keyboard::Keyboard(const Vector2 pb) :
    keyboard_base_rect({pb.x, pb.y,
        (KEY_WIDTH + 2.0f) * 14.0f,
        (KEY_HEIGHT + 2.0f) * 5.0f}),
    keyboard_map({
        // first row
        {VC_ESCAPE, {.x = pb.x + MARGIN_LEFT + 14 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_1, {.x = pb.x + MARGIN_LEFT + 13 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_2, {.x = pb.x + MARGIN_LEFT + 12 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_3, {.x = pb.x + MARGIN_LEFT + 11 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_4, {.x = pb.x + MARGIN_LEFT + 10 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_5, {.x = pb.x + MARGIN_LEFT + 9 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_6, {.x = pb.x + MARGIN_LEFT + 8 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_7, {.x = pb.x + MARGIN_LEFT + 7 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_8, {.x = pb.x + MARGIN_LEFT + 6 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_9, {.x = pb.x + MARGIN_LEFT + 5 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_0, {.x = pb.x + MARGIN_LEFT + 4 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_MINUS, {.x = pb.x + MARGIN_LEFT + 3 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_EQUALS, {.x = pb.x + MARGIN_LEFT + 2 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_BACK_SLASH, {.x = pb.x + MARGIN_LEFT + 1 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_BACKQUOTE, {.x = pb.x + MARGIN_LEFT + 0 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 4 * (KEY_HEIGHT + 1),
            .width = KEY_WIDTH, .height = KEY_HEIGHT}},

        //second row
        {VC_TAB, {.x = pb.x + MARGIN_LEFT  + 1 +  13.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH  * 1.5f, .height = KEY_HEIGHT}},
        {VC_Q, {.x = pb.x + MARGIN_LEFT + 1 + 12.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_W, {.x = pb.x + MARGIN_LEFT + 1 + 11.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_E, {.x = pb.x + MARGIN_LEFT + 1 + 10.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_R, {.x = pb.x + MARGIN_LEFT + 1 + 9.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_T, {.x = pb.x + MARGIN_LEFT + 1 + 8.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_Y, {.x = pb.x + MARGIN_LEFT + 1 + 7.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_U, {.x = pb.x + MARGIN_LEFT + 1 + 6.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_I, {.x = pb.x + MARGIN_LEFT + 1 + 5.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_O, {.x = pb.x + MARGIN_LEFT + 1 + 4.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_P, {.x = pb.x + MARGIN_LEFT + 1 + 3.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_OPEN_BRACKET, {.x = pb.x + MARGIN_LEFT + 1 + 2.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_CLOSE_BRACKET, {.x = pb.x + MARGIN_LEFT + 1 + 1.5f * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
             .width = KEY_WIDTH, .height = KEY_HEIGHT}},
        {VC_BACKSPACE, {.x = pb.x + MARGIN_LEFT + 0 * (KEY_WIDTH + 1), .y = pb.y + MARGIN_TOP + 3 * (KEY_HEIGHT + 1),
                     .width = KEY_WIDTH * 1.5f + 1, .height = KEY_HEIGHT}},
    })
{}

void Keyboard::update() {

}

void Keyboard::draw() const {
    DrawRectangleRounded(keyboard_base_rect, 0.2, 4,WHITE);
    DrawRectangleRoundedLinesEx(keyboard_base_rect, 0.2, 4, 3.0f, GRAY);

    for (auto const [key_code, rect]: keyboard_map ) {
        if (pressed_keys.contains(key_code)) {
            DrawRectangleRounded(rect, 0.2, 4, DARKGRAY);
        } else {
            DrawRectangleRounded(rect, 0.2, 4, LIGHTGRAY);
        }
    }
}

void Keyboard::press_key(const uint16_t key_code, const int paw_id) {
    if (! keyboard_map.contains(key_code)) {return;}
    pressed_keys[key_code] = paw_id;
}

auto Keyboard::release_key(const uint16_t key_code) -> int {
    const auto it = pressed_keys.find(key_code);
    const int paw_id = it->second;
    pressed_keys.erase(it);
    return paw_id;
}

auto Keyboard::get_key_center(const uint16_t key_code) const  -> Vector2{
    const auto it = keyboard_map.find(key_code);
    assert(it != keyboard_map.end());
    const auto [x, y, width, height] = it->second;
    return {.x = x + width / 2.0f, .y = y + height / 2.0f};
}

bool Keyboard::is_key_pressed(const uint16_t key_code) const {
    return pressed_keys.contains(key_code);
}