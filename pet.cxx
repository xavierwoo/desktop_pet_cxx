//
// Created by 吴 歆韵 on 2026/12/5.
//

#include "pet.hxx"

#include <iostream>
#include <mutex>
#include <queue>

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
        Eye({.x = -20.0f, .y = -15.0f}),
        Eye({.x = 20.0f, .y = -15.0f})
    })
{
}

void Pet::update() {
    for (auto& eye : eyes) {
        eye.update(body_position);
    }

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
    const Vector2 mouse_pos = mouse_moved_queue.front();
    mouse_moved_queue.pop();
    for (auto& eye : eyes) {
        eye.set_focus(mouse_pos);
    }
    return 1;
}