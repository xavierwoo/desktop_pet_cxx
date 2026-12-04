//
// Created by 吴 歆韵 on 2026/12/4.
//

#include "listener.hxx"
#include "uiohook.h"
#include "raymath.h"
#include <iostream>

static int mouse_x;
static int mouse_y;

static bool mouse_clicked = false;

auto get_mouse_position() -> Vector2 {
    const auto window_pos = GetWindowPosition();
    return Vector2Subtract({static_cast<float>(mouse_x), static_cast<float>(mouse_y)}, window_pos);
}

auto is_mouse_clicked() -> bool {
    if (mouse_clicked) {
        mouse_clicked = false;
        return true;
    }
    return false;
}

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_MOVED:
            mouse_x = event->data.mouse.x;
            mouse_y = event->data.mouse.y;
            break;
        case EVENT_MOUSE_CLICKED:
            mouse_clicked = true;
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
    mouse_clicked = false;
}
