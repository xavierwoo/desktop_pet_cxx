//
// Created by Ksavero Woo on 2026/12/4.
//

#ifndef DESKTOP_PET_CXX_LISTENER_HXX
#define DESKTOP_PET_CXX_LISTENER_HXX

#include <thread>
#include "raylib.h"
class Listener {
    std::thread listener_thread;
public:
    Listener();
    ~Listener();
};

auto get_mouse_position() -> Vector2;
auto is_mouse_clicked() -> bool;
void clear_events();

#endif //DESKTOP_PET_CXX_LISTENER_HXX
