//
// Created by Ksavero on 2026/12/5.
//

#include "pet.hxx"

#include <iostream>
#include <mutex>
#include <queue>
#include <print>
#include "raymath.h"

using std::print;

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

Pet::Pet() :
    body_position({
            .x = static_cast<float>(WINDOW_WIDTH) / 2.0f + 50.0f,
            .y = static_cast<float>(WINDOW_HEIGHT) / 3.0f
        }),
    body_radius(50.0f),
    showing_window_caption(true),
    eyes ({
        Eye({.x = -17.0f, .y = 0.0f}),
        Eye({.x = 17.0f, .y = 0.0f})
    }),
    limbs({
        Limb({.x = -40.0f, .y = -20.0f}, {.x = -60.0f, .y = 75.0f}, -1.0f),
        Limb({.x = 40.0f, .y = -20.0f}, {.x = 60.0f, .y = 75.0f}, 1.0f),
        Limb({.x = 25.0f, .y = 30.0f}, {.x = 30.0f, .y = 70.0f}, 1.0f),
        Limb({.x = -25.0f, .y = 30.0f}, {.x = -30.0f, .y = 70.0f}, -1.0f),
    }),
    mouse({body_position.x - 140.0f, body_position.y + 80.0f}),
    keyboard({body_position.x - 70.0f, body_position.y + 80.0f})
{
}

void Pet::update() {

    eyes_update();
    limbs_update();
    mouse.update();
    keyboard.update();

    toggle_pass_through();

    int process_count = 0;
    process_count += process_mouse_moved_event();
    process_count += process_mouse_left_pressed_event();
    process_mouse_left_released_event();
    process_count += process_mouse_right_pressed_event();
    process_mouse_right_released_quest();
    process_count += process_key_pressed_event();
    process_key_released_queue();

    if (process_count == 0) {
        SetTargetFPS(30);
    }else {
        SetTargetFPS(240);
    }
}

void Pet::draw() const {
    mouse.draw();
    keyboard.draw();
    for (auto& limb : limbs) {
        limb.draw();
    }
    DrawCircleV(body_position, body_radius, BLACK);
    for (auto& eye : eyes) {
        eye.draw();
    }
}

void Pet::toggle_pass_through() {

    if (IsKeyPressed(KEY_W)) {
        if (showing_window_caption) {
            showing_window_caption = false;
            SetWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        }
        else {
            showing_window_caption = true;
            ClearWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        }
    }

    //if (mouse_left_released == false) {return;}
    //std::lock_guard lock(mouse_moved_queue_mutex);
    //if (mouse_moved_queue.empty()) {return;}
    //const Vector2 mouse_pos = mouse_moved_queue.front();
    //if (CheckCollisionPointCircle(mouse_pos, body_position, body_radius)) {
    //    if (showing_window_caption) {
    //        showing_window_caption = false;
    //        SetWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
    //    } else {
    //        showing_window_caption = true;
    //        ClearWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
    //    }
    //}
}

auto Pet::process_mouse_left_pressed_event() -> int {
    if (! Listener::is_mouse_left_pressed()) {return 0;}
    limbs[0].set_is_pressing_mouse(true);
    mouse.press_left();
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
    const Vector2 real_mouse_pos = Vector2Subtract(mouse_g_pos, GetWindowPosition());
    for (auto& eye : eyes) {
        eye.set_focus(real_mouse_pos);
    }

    const Vector2 virtual_mouse_pos = mouse.get_position();

    if (limbs[0].has_key_target()) {limbs[0].clear_key_target();}
    limbs[0].set_mouse_target(virtual_mouse_pos);
    calculate_mouse_target(real_mouse_pos);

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

    const Vector2 key_center = keyboard.get_key_position(key_code);

    const int paw = get_nearest_paw(key_center);
    if (paw == -1) {return 0;}
    limbs[paw].set_key_target(key_center);
    keyboard.press_key(key_code, paw);
    for (auto& eye : eyes) {
        eye.set_focus(key_center);
    }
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
        const float distance = Vector2Distance(paw_position, target) + static_cast<float>(i / 2) * 80;
        if (distance < min_distance) {
            min_distance = distance;
            nearest_paw = i;
            if (nearest_paw >= 1) {return nearest_paw;}
        }
    }
    return nearest_paw;
}
