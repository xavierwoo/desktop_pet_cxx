//
// Created by Ksavero on 2026/12/5.
//

#ifndef DESKTOP_PET_CXX_PET_HXX
#define DESKTOP_PET_CXX_PET_HXX

#include "raylib.h"
#include <array>
#include <random>
#include "eye.hxx"
#include "limb.hxx"
#include "mouse.hxx"
#include "keyboard.hxx"
#include "listener.hxx"
#include "fur.hxx"

class Pet {

    enum class EyeState {
        STARING, BLINKING
    };

    Listener listener;

    Vector2 body_position;
    float body_radius;

    bool showing_window_caption;

    EyeState eye_state{EyeState::BLINKING};
    std::array<Eye, 2> eyes;
    float eye_stare_timer{0};
    float eye_blink_timer{0};
    std::mt19937 rng{std::random_device{}()};

    std::array<Limb, 4> limbs;
    Fur fur;

    Mouse mouse;
    Keyboard keyboard;

    bool mouse_left_clicked{false};
    Vector2 mouse_window_pos{};

    void toggle_pass_through();

    auto process_mouse_left_pressed_event() -> int;
    void process_mouse_left_released_event();
    auto process_mouse_right_pressed_event() -> int;
    void process_mouse_right_released_quest();
    auto process_mouse_moved_event() -> int;
    auto process_key_pressed_event() -> int;
    void process_key_released_queue();

    void eyes_update();
    void limbs_update();

    void calculate_mouse_target(Vector2);

    auto get_nearest_paw(Vector2) const -> int;
public:
    Pet();
    ~Pet() = default;

    void update();
    void draw() const;

    [[nodiscard]] auto get_body_position() const -> Vector2 { return body_position; }
};


#endif //DESKTOP_PET_CXX_PET_HXX
