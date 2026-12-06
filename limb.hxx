//
// Created by 吴 歆韵 on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_LIMB_HXX
#define DESKTOP_PET_CXX_LIMB_HXX

#include <optional>
#include "raylib.h"

class Limb {
    const Vector2 anker_base;
    const Vector2 paw_base;
    const float bend_direction;

    Vector2 points[3]{};

    std::optional<Vector2> mouse_target{std::nullopt};
    float mouse_idle_timer{0.0f};
    Vector2 paw_offset{};

    bool is_pressing{false};

    void calculate_elbow();

    void paw_update(Vector2);
    static auto calc_paw_movement(Vector2, Vector2) -> Vector2;

public:
    Limb(Vector2, Vector2, float);
    ~Limb() = default;

    void update(Vector2);
    void draw() const;

    void set_mouse_target(Vector2);

    [[nodiscard]] auto get_paw_position() const -> Vector2 {return points[2];}
    void set_is_pressing(const bool value){is_pressing = value;};
};


#endif //DESKTOP_PET_CXX_LIMB_HXX
