//
// Created by 吴 歆韵 on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_MOUSE_HXX
#define DESKTOP_PET_CXX_MOUSE_HXX

#include "raylib.h"
#include <optional>

class Mouse {
    const Vector2 position_base;
    Rectangle mouse_rect;

    std::optional<Vector2> target{std::nullopt};

public:
    Mouse(Vector2);
    ~Mouse() = default;

    void update();
    void draw() const;

    [[nodiscard]] auto get_position() const -> Vector2;
    void set_target(Vector2);
};


#endif //DESKTOP_PET_CXX_MOUSE_HXX
