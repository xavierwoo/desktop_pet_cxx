//
// Created by 吴 歆韵 on 2026/12/4.
//

#include "listener.hxx"
extern "C" {
    #include "uiohook.h"
}
#include <iostream>

int mouse_x;
int mouse_y;

static void dispatch_proc(uiohook_event *event) {
    switch (event->type) {
        case EVENT_MOUSE_MOVED:
            mouse_x = event->data.mouse.x;
            mouse_y = event->data.mouse.y;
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