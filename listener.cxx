//
// Created by Ksavero Woo on 2026/12/4.
//

#include "listener.hxx"
#include "uiohook.h"
#include <atomic>
#include <utility>
using std::atomic, std::optional, std::nullopt, std::pair;

static atomic<bool> mouse_left_pressed{false};
static atomic<bool> mouse_left_released{true};

static atomic<bool> mouse_right_pressed{false};
static atomic<bool> mouse_right_released{true};

static atomic<optional<MouseGlobalPosition>> mouse_global_position{nullopt};

static atomic<optional<uint16_t>> key_pressed{nullopt};
static atomic<optional<uint16_t>> key_released{nullopt};

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_PRESSED:
        case EVENT_MOUSE_DRAGGED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_pressed.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_pressed.store(true);
            }
        case EVENT_MOUSE_WHEEL:
        case EVENT_MOUSE_MOVED:
            mouse_global_position.store(MouseGlobalPosition{
                .x = event->data.mouse.x, .y = event->data.mouse.y});
            break;
        case EVENT_MOUSE_RELEASED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_released.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_released.store(true);
            }
            break;
        case EVENT_KEY_PRESSED:
            key_pressed.store(event->data.keyboard.keycode);
            break;
        case EVENT_KEY_RELEASED:
            key_released.store(event->data.keyboard.keycode);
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

auto Listener::is_mouse_left_pressed() -> bool {
    return mouse_left_pressed.exchange(false);
}

auto Listener::is_mouse_left_released() -> bool {
    return mouse_left_released.exchange(false);
}

auto Listener::is_mouse_right_pressed() -> bool {
    return mouse_right_pressed.exchange(false);
}

auto Listener::is_mouse_right_released() -> bool {
    return mouse_right_released.exchange(false);
}

auto Listener::is_mouse_moved() -> optional<MouseGlobalPosition> {
    return mouse_global_position.exchange(nullopt);
}

auto Listener::is_key_pressed() -> optional<uint16_t> {
    return key_pressed.exchange(nullopt);
}

auto Listener::is_key_released() -> optional<uint16_t> {
    return key_released.exchange(nullopt);
}