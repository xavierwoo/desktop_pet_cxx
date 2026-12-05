//
// Created by Ksavero Woo on 2026/12/4.
//

#include "listener.hxx"
#include "uiohook.h"
#include "raymath.h"
#include <iostream>
#include <atomic>

using std::atomic;

static atomic<int> mouse_x;
static atomic<int> mouse_y;
static atomic<bool> mouse_clicked = false;

auto get_mouse_position() -> Vector2 {
    const auto window_pos = GetWindowPosition();
    return Vector2Subtract({static_cast<float>(mouse_x), static_cast<float>(mouse_y)}, window_pos);
}

auto is_mouse_clicked() -> bool {
    return mouse_clicked.exchange(false);
}

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_MOVED:
            mouse_x.store(event->data.mouse.x);
            mouse_y.store(event->data.mouse.y);
            break;
        case EVENT_MOUSE_CLICKED:
            mouse_clicked.store(true);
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

void clear_events() {
    mouse_clicked.store(false);
}
