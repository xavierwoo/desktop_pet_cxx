//
// Created by Ksavero on 2026/12/6.
//

#ifndef DESKTOP_PET_CXX_LIMB_HXX
#define DESKTOP_PET_CXX_LIMB_HXX

#include <optional>
#include <array>
#include "raylib.h"

class Limb {
    const Vector2 anker_base;
    const Vector2 paw_base;
    const float bend_direction;

    Vector2 arm_points[3]{};
    std::array<Vector2, 3> finger_points{};

    std::optional<Vector2> mouse_target{std::nullopt};
    std::optional<Vector2> key_target{std::nullopt};
    float mouse_idle_timer{0.0f};
    Vector2 paw_offset{};

    bool is_pressing_mouse{false};

    void calculate_elbow();

    void paw_update(Vector2);
    static auto calc_paw_movement(Vector2, Vector2) -> Vector2;
    void mouse_idle_update(Vector2);
    void calculate_finger_points();

public:
    Limb(Vector2, Vector2, float);
    ~Limb() = default;

    void update(Vector2);
    void draw() const;

    void set_mouse_target(Vector2);
    void set_key_target(Vector2);
    void clear_key_target();

    [[nodiscard]] auto get_paw_position() const -> Vector2 {return arm_points[2];}
    [[nodiscard]] auto get_anker_position() const -> Vector2 {return arm_points[0];}
    void set_is_pressing_mouse(const bool value){is_pressing_mouse = value;}
    [[nodiscard]] bool is_busy() const {return mouse_target.has_value() || key_target.has_value();}
    [[nodiscard]] auto has_key_target() const -> bool {return key_target.has_value();}
};


#endif //DESKTOP_PET_CXX_LIMB_HXX
