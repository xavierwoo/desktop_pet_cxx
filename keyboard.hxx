//
// Created by 吴 歆韵 on 2026/12/6.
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

    void press_key(uint16_t);
    void release_key(uint16_t);

    auto get_key_center(uint16_t) const -> Vector2;
};


#endif //DESKTOP_PET_CXX_KEYBOARD_HXX
