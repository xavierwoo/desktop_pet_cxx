//
// Created by Ksavero on 2026/12/5.
//

#include "pet.hxx"

#include <iostream>
#include <mutex>
#include <print>
#include "raymath.h"
#include "listener.hxx"

using std::print;

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

Pet::Pet() :
    body_position({
            .x = static_cast<float>(WINDOW_WIDTH) / 2.0f + 50.0f,
            .y = static_cast<float>(WINDOW_HEIGHT) / 3.0f
        }),
    body_radius(40.0f),
    showing_window_caption(true),
    eyes ({
        Eye({.x = -17.0f, .y = 0.0f}),
        Eye({.x = 17.0f, .y = 0.0f})
    }),
    limbs({
        Limb({.x = -30.0f, .y = -20.0f}, {.x = -60.0f, .y = 75.0f}, -1.0f),
        Limb({.x = 30.0f, .y = -20.0f}, {.x = 60.0f, .y = 75.0f}, 1.0f),
        Limb({.x = 25.0f, .y = 30.0f}, {.x = 30.0f, .y = 70.0f}, 1.0f),
        Limb({.x = -25.0f, .y = 30.0f}, {.x = -30.0f, .y = 70.0f}, -1.0f),
    }),
    fur(body_position, body_radius, rng),
    mouse({body_position.x - 140.0f, body_position.y + 80.0f}),
    keyboard({body_position.x - 70.0f, body_position.y + 80.0f})
{
}

void Pet::update() {

    eyes_update();
    limbs_update();
    fur.update();
    mouse.update();
    keyboard.update();

    int process_count = 0;
    process_count += process_mouse_moved_event();
    process_count += process_mouse_left_pressed_event();
    process_mouse_left_released_event();
    process_count += process_mouse_right_pressed_event();
    process_mouse_right_released_quest();
    process_count += process_key_pressed_event();
    process_key_released_queue();

    toggle_pass_through();

    if (process_count == 0) {
        SetTargetFPS(30);
    }else {
        SetTargetFPS(240);
    }
}

void Pet::draw() const {
    mouse.draw();
    keyboard.draw();
    fur.draw();
    for (auto& limb : limbs) {
        limb.draw();
    }
    DrawCircleV(body_position, body_radius, BLACK);
    for (auto& eye : eyes) {
        eye.draw();
    }
}

void Pet::toggle_pass_through() {
    if (mouse_left_clicked == false) {return;}
    if (CheckCollisionPointCircle(mouse_window_pos, body_position, body_radius)) {
        if (showing_window_caption) {
            showing_window_caption = false;
            SetWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        } else {
            showing_window_caption = true;
            ClearWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        }
    }
    mouse_left_clicked = false;
}

auto Pet::process_mouse_left_pressed_event() -> int {
    if (! Listener::is_mouse_left_pressed()) {return 0;}
    limbs[0].set_is_pressing_mouse(true);
    mouse.press_left();
    mouse_left_clicked = true;
    return 1;
}

void Pet::process_mouse_left_released_event() {
    if (! Listener::is_mouse_left_released()) { return; }
    mouse.release_left();
    limbs[0].set_is_pressing_mouse(false);
}

auto Pet::process_mouse_right_pressed_event() -> int {
    if (! Listener::is_mouse_right_pressed()) {return 0;}
    limbs[0].set_is_pressing_mouse(true);
    mouse.press_right();
    return 1;
}

void Pet::process_mouse_right_released_quest() {
    if (! Listener::is_mouse_right_released()) { return; }
    mouse.release_right();
    limbs[0].set_is_pressing_mouse(false);
}

auto Pet::process_mouse_moved_event()-> int {
    const auto mouse_g_pos_opt = Listener::is_mouse_moved();
    if (!mouse_g_pos_opt.has_value()){return 0;}
    const auto mouse_g_pos = Vector2{
        .x = static_cast<float>(mouse_g_pos_opt->x),
        .y = static_cast<float>(mouse_g_pos_opt->y)
    };
    mouse_window_pos = Vector2Subtract(mouse_g_pos, GetWindowPosition());

    float eye_move_distance{0};
    // set eye movement
    for (auto& eye : eyes) {
        eye_move_distance = eye.set_focus(mouse_window_pos);
    }

    // set fur movement
    const auto [x, y] = Vector2Subtract(mouse_window_pos, body_position);
    float degree = std::atan2f(y, x) * RAD2DEG;
    const float force_strength = eye_move_distance * 0.01f;
    fur.add_force(degree, 45, force_strength);
    degree += 180;
    if (degree >= 360) degree -= 360;
    fur.add_force(degree, 45, -force_strength);

    // set right arm and mouse movement
    const Vector2 virtual_mouse_pos = mouse.get_position();
    if (limbs[0].has_key_target()) {limbs[0].clear_key_target();}
    limbs[0].set_mouse_target(virtual_mouse_pos);
    calculate_mouse_target(mouse_window_pos);

    return 1;
}

void Pet::calculate_mouse_target(const Vector2 real_mouse_pos) {
    const float screen_w_half = static_cast<float>(GetMonitorWidth(0)) / 2.0f;
    const float screen_h_half = static_cast<float>(GetMonitorHeight(0)) / 2.0f;
    const Vector2 virtual_mouse_offset = {
        .x = real_mouse_pos.x / screen_w_half * 20.0f,
        .y = real_mouse_pos.y / screen_h_half * 20.0f
    };
    mouse.set_target(virtual_mouse_offset);
}

auto Pet::process_key_pressed_event() -> int {
    const auto key_code_opt = Listener::is_key_pressed();
    if (!key_code_opt.has_value()){return 0;}
    const uint16_t key_code = key_code_opt.value();
    if (! keyboard.has_key(key_code)) {return 0;}
    if (keyboard.is_key_pressed(key_code)) {return 1;}

    const Vector2 key_position = keyboard.get_key_position(key_code);

    // set arm and eye movement
    const int paw = get_nearest_paw(key_position);
    if (paw == -1) {return 0;}
    limbs[paw].set_key_target(key_position);
    keyboard.press_key(key_code, paw);
    for (auto& eye : eyes) {
        eye.set_focus(key_position);
    }

    // set fur movement
    const Vector2 limb_anker = limbs[paw].get_anker_position();
    const auto direction = Vector2Subtract(key_position, limb_anker);
    float force_strength = Vector2Length(direction) / 10.0f;
    float force_degree;
    if (paw == 0){force_degree = 180.0f; force_strength *= -1.0f;}
    else if (paw == 1){force_degree = 0.0f; force_strength *= -1.0f;}
    else if (paw == 2){force_degree = 70.0f;}
    else {force_degree = 110.0f;}
    fur.add_force(force_degree, 45, force_strength);

    return 1;
}

void Pet::process_key_released_queue() {
    const auto key_code_opt = Listener::is_key_released();
    if (!key_code_opt.has_value()){return;}
    const uint16_t key_code = key_code_opt.value();

    if (! keyboard.has_key(key_code)) {return;}
    const int paw = keyboard.release_key(key_code);
    if (paw >= 0){limbs[paw].clear_key_target();}
}

void Pet::eyes_update(){
    float eye_radius_y = Eye::EYE_RADIUS;
    switch (eye_state) {
        case EyeState::STARING:
            if (eye_stare_timer > 0.0f) {
                eye_stare_timer -= GetFrameTime();
            } else {
                eye_state = EyeState::BLINKING;
                eye_blink_timer = 0.0f;
            }
            break;
        case EyeState::BLINKING:
            if (eye_blink_timer < PI) {
                eye_blink_timer += GetFrameTime() * 20.0f;
                const float factor = std::clamp(std::sinf(eye_blink_timer), 0.0f, 1.0f);
                eye_radius_y = Eye::EYE_RADIUS * (1.0f - factor);
            } else {
                eye_state = EyeState::STARING;
                std::uniform_real_distribution<float> dis(0.0f, 10.0f);
                eye_stare_timer = dis(rng);
            }
            break;
    }
    for (auto& eye : eyes) {
        eye.update(body_position, eye_radius_y);
    }
}

void Pet::limbs_update() {
    for (auto& limb : limbs) {
        limb.update(body_position);
    }
}

auto Pet::get_nearest_paw(const Vector2 target) const -> int {
    float min_distance = std::numeric_limits<float>::max();
    int nearest_paw = -1;
    for (int i = 0; i < limbs.size(); ++i) {
        if (limbs[i].is_busy()) {continue;}
        const Vector2 paw_position = limbs[i].get_paw_position();
        float distance = Vector2Distance(paw_position, target) ;
        if (i > 1) {
            distance += 80;
        }
        if (distance < min_distance) {
            min_distance = distance;
            nearest_paw = i;
        }
    }
    return nearest_paw;
}
