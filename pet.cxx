//
// Created by 吴 歆韵 on 2026/12/5.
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

extern std::queue<Vector2> mouse_left_pressed_queue;
extern std::mutex mouse_left_pressed_queue_mutex;

extern std::queue<Vector2> mouse_moved_queue;
extern std::mutex mouse_moved_queue_mutex;

Pet::Pet() :
    body_position({
            .x = static_cast<float>(WINDOW_WIDTH) / 2.0f,
            .y = static_cast<float>(WINDOW_HEIGHT) / 3.0f
        }),
    body_radius(50.0f),
    showing_window_caption(true),
    eyes ({
        Eye({.x = -17.0f, .y = 0.0f}),
        Eye({.x = 17.0f, .y = 0.0f})
    }),
    limbs({
        Limb({.x = -40.0f, .y = -20.0f}, {.x = -60.0f, .y = 50.0f}, -1.0f),
        Limb({.x = 40.0f, .y = -20.0f}, {.x = 60.0f, .y = 50.0f}, 1.0f),
        Limb({.x = -25.0f, .y = 30.0f}, {.x = -30.0f, .y = 70.0f}, -1.0f),
        Limb({.x = 25.0f, .y = 30.0f}, {.x = 30.0f, .y = 70.0f}, 1.0f),
    }),
    mouse({body_position.x - 120.0f, body_position.y + 80.0f})
{
}

void Pet::update() {

    eyes_update();
    limbs_update();
    mouse.update();

    toggle_pass_through();

    int process_count = 0;
    process_count += process_mouse_moved_queue();
    process_count += process_mouse_left_queue();

    if (process_count == 0) {
        SetTargetFPS(30);
    }else {
        SetTargetFPS(240);
    }
}

void Pet::draw() const {
    mouse.draw();
    for (auto& limb : limbs) {
        limb.draw();
    }
    DrawCircleV(body_position, body_radius, BLACK);
    for (auto& eye : eyes) {
        eye.draw();
    }
}

void Pet::toggle_pass_through() {
    std::lock_guard lock(mouse_left_pressed_queue_mutex);
    if (mouse_left_pressed_queue.empty()) {return;}
    const Vector2 mouse_pos = mouse_left_pressed_queue.front();
    if (CheckCollisionPointCircle(mouse_pos, body_position, body_radius)) {
        if (showing_window_caption) {
            showing_window_caption = false;
            SetWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        } else {
            showing_window_caption = true;
            ClearWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        }
    }
}

auto Pet::process_mouse_left_queue() -> int {
    std::lock_guard lock(mouse_left_pressed_queue_mutex);
    if (mouse_left_pressed_queue.empty()) {return 0;}
    const Vector2 mouse_pos = mouse_left_pressed_queue.front();
    mouse_left_pressed_queue.pop();
    for (auto& eye : eyes) {
        eye.set_focus(mouse_pos);
    }
    return 1;
}

auto Pet::process_mouse_moved_queue()-> int {
    std::lock_guard lock(mouse_moved_queue_mutex);
    if (mouse_moved_queue.empty()) {return 0;}
    const Vector2 real_mouse_pos = mouse_moved_queue.front();
    mouse_moved_queue.pop();
    for (auto& eye : eyes) {
        eye.set_focus(real_mouse_pos);
    }

    const Vector2 virtual_mouse_pos = mouse.get_position();
    limbs[0].set_mouse_target(virtual_mouse_pos);

    const float screen_w_half = static_cast<float>(GetMonitorWidth(0)) / 2.0f;
    const float screen_h_half = static_cast<float>(GetMonitorHeight(0)) / 2.0f;

    const Vector2 virtual_mouse_offset = {
        .x = real_mouse_pos.x / screen_w_half * 20.0f,
        .y = real_mouse_pos.y / screen_h_half * 20.0f
    };

    mouse.set_target(virtual_mouse_offset);

    return 1;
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