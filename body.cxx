//
// Created by 吴 歆韵 on 2026/12/4.
//

#include "body.hxx"
#include "raylib.h"

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

Vector2 body_position;
static float body_radius = 50.0f;
static int showing_window_caption = 1;

void init_body() {
    body_position = (Vector2){
        .x = (float)WINDOW_WIDTH / 2.0f,
        .y = (float)WINDOW_HEIGHT / 3.0f
    };
}

void destroy_body() {

}

void update_body() {

}

void draw_body() {
    DrawCircleV(body_position, body_radius, BLACK);
}