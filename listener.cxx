//
// Created by Ksavero Woo on 2026/12/4.
//

#include "listener.hxx"
#include "uiohook.h"
#include <atomic>
#include <iostream>
#include <utility>
#include <format>

using std::atomic, std::optional, std::nullopt, std::pair;
using std::queue;
using std::cerr, std::format;

static atomic<bool> mouse_left_pressed{false};
static atomic<bool> mouse_left_released{false};

static atomic<bool> mouse_right_pressed{false};
static atomic<bool> mouse_right_released{false};

static atomic<optional<MouseGlobalPosition>> mouse_global_position{nullopt};

static queue<uint16_t> key_pressed;
static std::mutex key_pressed_mutex;

static queue<uint16_t> key_released;
static std::mutex key_released_mutex;

static bool singleton_flag{false};

static void push_bounded(std::queue<uint16_t>& q, std::mutex& mutex, const uint16_t keycode) {
    constexpr auto MAX_QUEUE_SIZE = 64;
    std::lock_guard lock{mutex};
    q.push(keycode);
    if (q.size() >= MAX_QUEUE_SIZE) {q.pop();}
}

static void push_key_pressed(const uint16_t keycode) {
    push_bounded(key_pressed, key_pressed_mutex,keycode);
}

static void push_key_released(const uint16_t keycode) {
    push_bounded(key_released, key_released_mutex, keycode);
}

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_PRESSED:
        case EVENT_MOUSE_DRAGGED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_pressed.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_pressed.store(true);
            }
        case EVENT_MOUSE_MOVED:
            mouse_global_position.store(MouseGlobalPosition{
                .x = event->data.mouse.x, .y = event->data.mouse.y});
            break;
        case EVENT_MOUSE_WHEEL:
            mouse_global_position.store(MouseGlobalPosition{
                .x = event->data.wheel.x, .y = event->data.wheel.y});
            break;
        case EVENT_MOUSE_RELEASED:
            if (event->data.mouse.button == MOUSE_BUTTON1) {
                mouse_left_released.store(true);
            } else if (event->data.mouse.button == MOUSE_BUTTON2) {
                mouse_right_released.store(true);
            }
            break;
        case EVENT_KEY_PRESSED:
            push_key_pressed(event->data.keyboard.keycode);
            break;
        case EVENT_KEY_RELEASED:
            push_key_released(event->data.keyboard.keycode);
            break;
        default:
            break;
    }
}

static void listen() {
    const auto status = hook_run();
    if (status != UIOHOOK_SUCCESS) {
        throw std::runtime_error("Failed to start uiohook");
    }
}

Listener::Listener() {
    if (singleton_flag) {
        throw std::logic_error("Only one Listener instance is allowed.");
    }
    singleton_flag = true;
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
    optional<uint16_t> key_code{nullopt};
    {
        std::lock_guard lock{key_pressed_mutex};
        if (key_pressed.empty()) {return key_code;}
        key_code = key_pressed.front();
        key_pressed.pop();
    }
    return key_code;
}

auto Listener::is_key_released() -> optional<uint16_t> {
    optional<uint16_t> key_code{nullopt};
    {
        std::lock_guard lock{key_released_mutex};
        if (key_released.empty()) {return key_code;}
        key_code = key_released.front();
        key_released.pop();
    }
    return key_code;
}
