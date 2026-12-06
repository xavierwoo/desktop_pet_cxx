//
// Created by 吴 歆韵 on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_KEYBOARD_HXX
#define DESKTOP_PET_CXX_KEYBOARD_HXX

#include "raylib.h"

class Keyboard {

    Rectangle keyboard_base_rect;

public:
    Keyboard(Vector2);
    ~Keyboard() = default;

    void update();
    void draw() const;
};


#endif //DESKTOP_PET_CXX_KEYBOARD_HXX
