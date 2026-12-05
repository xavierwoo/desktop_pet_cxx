//
// Created by Ksavero Woo on 2026/12/4.
//

#include "listener.hxx"
#include "uiohook.h"
#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <atomic>
#include <queue>
#include <mutex>

using std::atomic;

std::queue<Vector2> mouse_left_pressed_queue;
std::mutex mouse_left_pressed_queue_mutex;

std::queue<Vector2> mouse_moved_queue;
std::mutex mouse_moved_queue_mutex;

static auto mouse_global_to_local(const int x, const int y) -> Vector2 {
    const Vector2 mouse_global_pos {
        .x = static_cast<float>(x), .y = static_cast<float>(y)
    };
    const Vector2 window_pos = GetWindowPosition();
    return Vector2Subtract(mouse_global_pos, window_pos);
}

static void push_mouse_left_pressed_queue(const uiohook_event* event) {
    const auto mouse_pos = mouse_global_to_local(event->data.mouse.x, event->data.mouse.y);
    std::lock_guard lock(mouse_left_pressed_queue_mutex);
    mouse_left_pressed_queue.push(mouse_pos);
}

static void push_mouse_moved_queue(const uiohook_event* event) {
    const auto mouse_pos = mouse_global_to_local(event->data.mouse.x, event->data.mouse.y);
    std::lock_guard lock(mouse_moved_queue_mutex);
    mouse_moved_queue.push(mouse_pos);
}

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_PRESSED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                push_mouse_left_pressed_queue(event);
            }
            break;
        case EVENT_MOUSE_MOVED:
            push_mouse_moved_queue(event);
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
