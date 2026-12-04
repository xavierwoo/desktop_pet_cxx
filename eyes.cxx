//
// Created by 吴 歆韵 on 2026/12/4.
//

#include "eyes.hxx"
#include "raylib.h"
#include "raymath.h"

extern const Vector2 body_position;
extern const int mouse_x;
extern const int mouse_y;

static const Vector2 left_eye_offset_base = (Vector2){.x = -20.0f, .y = -15.0f};
static const Vector2 right_eye_offset_base = (Vector2){.x = 20.0f, .y = -15.0f};

static const float EYE_RADIUS = 10.0f;
static const float IRIS_RADIUS = 5.0f;

static Vector2 left_eye_pos;
static Vector2 left_iris_pos;
static Vector2 right_eye_pos;
static Vector2 right_iris_pos;

static Vector2 focus_point = {0, 0};
static float focus_time_elapsed = 0;
static const float MAX_FOCUS_TIME = 3.0f;

void init_eyes() {

}

void destroy_eyes() {

}

static auto get_mouse_position() -> Vector2 {
    auto window_pos = GetWindowPosition();
    return Vector2Subtract({static_cast<float>(mouse_x), static_cast<float>(mouse_y)}, window_pos);
}

static void calculate_eye_position() {
    left_eye_pos = Vector2Add(body_position, left_eye_offset_base);
    right_eye_pos = Vector2Add(body_position, right_eye_offset_base);

    const Vector2 mouse_pos = get_mouse_position();

    const Vector2 left_iris_direction = Vector2Normalize(Vector2Subtract(mouse_pos, left_eye_pos));
    const Vector2 left_iris_offset = Vector2Scale(left_iris_direction, EYE_RADIUS - IRIS_RADIUS);
    left_iris_pos = Vector2Add(left_eye_pos, left_iris_offset);

    const Vector2 right_iris_direction = Vector2Normalize(Vector2Subtract(mouse_pos, right_eye_pos));
    const Vector2 right_iris_offset = Vector2Scale(right_iris_direction, EYE_RADIUS - IRIS_RADIUS);
    right_iris_pos = Vector2Add(right_eye_pos, right_iris_offset);
}

void update_eyes() {
    calculate_eye_position();
}

void draw_eyes() {
    DrawCircleV(left_eye_pos, EYE_RADIUS, WHITE);
    DrawCircleV(left_iris_pos, IRIS_RADIUS, BLACK);
    DrawCircleV(right_eye_pos, EYE_RADIUS, WHITE);
    DrawCircleV(right_iris_pos, IRIS_RADIUS, BLACK);
}