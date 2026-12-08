//
// Created by Ksavero on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_MOUSE_HXX
#define DESKTOP_PET_CXX_MOUSE_HXX

#include "raylib.h"
#include <optional>

class Mouse {
    const Vector2 position_base;
    Rectangle mouse_rect;
    Rectangle left_button_rect;
    Rectangle right_button_rect;

    bool pressing_left{false};
    bool pressing_right{false};

    std::optional<Vector2> target{std::nullopt};

public:
    Mouse(Vector2);
    ~Mouse() = default;

    void update();
    void draw() const;

    [[nodiscard]] auto get_position() const -> Vector2;
    void set_target(Vector2);
    void press_left();
    void release_left();

    void press_right();
    void release_right();

    [[nodiscard]] auto is_pressing() const -> bool {return pressing_left;}
};


#endif //DESKTOP_PET_CXX_MOUSE_HXX
