//
// Created by Ksavero on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_KEYBOARD_HXX
#define DESKTOP_PET_CXX_KEYBOARD_HXX

#include "raylib.h"
#include <unordered_map>
#include <string>

class Keyboard {

    Rectangle keyboard_base_rect;

    std::unordered_map<uint16_t, Rectangle> keyboard_map;
    std::unordered_map<uint16_t, int> pressed_keys;

public:
    Keyboard(Vector2);
    ~Keyboard() = default;

    void update();
    void draw() const;

    void press_key(uint16_t, int);
    auto release_key(uint16_t) -> int;

    [[nodiscard]] auto get_key_position(uint16_t) const -> Vector2;
    [[nodiscard]] bool is_key_pressed(uint16_t) const;
    [[nodiscard]] bool has_key(const uint16_t key_code) const {return keyboard_map.contains(key_code);}
};


#endif //DESKTOP_PET_CXX_KEYBOARD_HXX
