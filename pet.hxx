//
// Created by 吴 歆韵 on 2026/12/5.
//

#ifndef DESKTOP_PET_CXX_PET_HXX
#define DESKTOP_PET_CXX_PET_HXX

#include "raylib.h"
#include <array>
#include "eye.hxx"

class Eye;

class Pet {
    Vector2 body_position;
    float body_radius;

    bool showing_window_caption;

    std::array<Eye, 2> eyes;

    void toggle_pass_through();

    auto process_mouse_left_queue() -> int;
    auto process_mouse_moved_queue() -> int;

public:
    Pet();
    ~Pet() = default;

    void update();
    void draw() const;

    [[nodiscard]] auto get_body_position() const -> Vector2 { return body_position; }
};


#endif //DESKTOP_PET_CXX_PET_HXX
