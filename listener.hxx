//
// Created by Ksavero Woo on 2026/12/4.
//

#ifndef DESKTOP_PET_CXX_LISTENER_HXX
#define DESKTOP_PET_CXX_LISTENER_HXX

#include <optional>
#include <thread>
#include <queue>
#include <mutex>

struct MouseGlobalPosition {
    int x, y;
};

class Listener {
    std::thread listener_thread;
public:
    Listener();
    ~Listener();

    static auto is_mouse_left_pressed() -> bool;
    static auto is_mouse_left_released() -> bool;
    static auto is_mouse_right_pressed() -> bool;
    static auto is_mouse_right_released() -> bool;
    static auto is_mouse_moved() -> std::optional<MouseGlobalPosition>;
    static auto is_key_pressed() -> std::optional<uint16_t>;
    static auto is_key_released() -> std::optional<uint16_t>;
};


#endif //DESKTOP_PET_CXX_LISTENER_HXX
