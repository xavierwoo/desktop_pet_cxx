//
// Created by Ksavero Woo on 2026/12/4.
//

#include "listener.hxx"
#include "uiohook.h"
#include "raylib.h"
#include "raymath.h"
#include <atomic>
#include <queue>
#include <mutex>

std::atomic<bool> mouse_left_pressed{false};
std::atomic<bool> mouse_left_released{true};
std::atomic<bool> mouse_right_pressed{false};
std::atomic<bool> mouse_right_released{true};

std::queue<Vector2> mouse_moved_queue;
std::mutex mouse_moved_queue_mutex;

std::queue<uint16_t> key_pressed_queue;
std::mutex key_pressed_queue_mutex;

std::queue<uint16_t> key_released_queue;
std::mutex key_released_queue_mutex;

static auto mouse_global_to_local(const int x, const int y) -> Vector2 {
    const Vector2 mouse_global_pos {
        .x = static_cast<float>(x), .y = static_cast<float>(y)
    };
    const Vector2 window_pos = GetWindowPosition();
    return Vector2Subtract(mouse_global_pos, window_pos);
}

static void push_mouse_moved_queue(const uiohook_event* event) {
    const auto mouse_pos = mouse_global_to_local(event->data.mouse.x, event->data.mouse.y);
    std::lock_guard lock(mouse_moved_queue_mutex);
    mouse_moved_queue.push(mouse_pos);
}

static void push_key_queue(const uiohook_event* event, const bool is_pressed) {
    const auto key_code = event->data.keyboard.keycode;
    if (is_pressed) {
        std::lock_guard lock(key_pressed_queue_mutex);
        key_pressed_queue.push(key_code);
    } else {
        std::lock_guard lock(key_released_queue_mutex);
        key_released_queue.push(key_code);
    }
}

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_PRESSED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_pressed.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_pressed.store(true);
            }
            push_mouse_moved_queue(event);
            break;
        case EVENT_MOUSE_WHEEL:
        case EVENT_MOUSE_MOVED:
            push_mouse_moved_queue(event);
            break;
        case EVENT_MOUSE_RELEASED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_released.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_released.store(true);
            }
            break;
        case EVENT_MOUSE_DRAGGED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_pressed.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_pressed.store(true);
            }
            push_mouse_moved_queue(event);
            break;
        case EVENT_KEY_PRESSED:
            push_key_queue(event, true);
            break;
        case EVENT_KEY_RELEASED:
            push_key_queue(event, false);
            break;
        default:
            break;
    }
}

static void listen() {
    hook_run();
}

Listener::Listener() {
    hook_set_dispatch_proc(dispatch_proc);
    listener_thread = std::thread(listen);
}

Listener::~Listener() {
    hook_stop();
    listener_thread.join();
}
