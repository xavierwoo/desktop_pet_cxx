//
// Created by Ksavero Woo on 2026/12/4.
//

#include "body.hxx"
#include "raylib.h"
#include "listener.hxx"

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

Vector2 body_position;
static float body_radius = 50.0f;
static bool showing_window_caption = true;

void init_body() {
    body_position = (Vector2){
        .x = (float)WINDOW_WIDTH / 2.0f,
        .y = (float)WINDOW_HEIGHT / 3.0f
    };
}

void destroy_body() {

}

void update_body() {
    const auto mouse_pos = get_mouse_position();
    if (CheckCollisionPointCircle(mouse_pos, body_position, body_radius)
        && is_mouse_clicked()) {
        if (showing_window_caption) {
            showing_window_caption = false;
            SetWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        } else {
            showing_window_caption = true;
            ClearWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_MOUSE_PASSTHROUGH);
        }
    }
}

void draw_body() {
    DrawCircleV(body_position, body_radius, BLACK);
}