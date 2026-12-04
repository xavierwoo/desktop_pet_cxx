#include "raylib.h"
#include "listener.hxx"
#include "body.hxx"
#include "eyes.hxx"

extern const int WINDOW_WIDTH = 400;
extern const int WINDOW_HEIGHT = 400;

static void init() {
    SetConfigFlags(
        FLAG_WINDOW_TRANSPARENT |
        // FLAG_WINDOW_UNDECORATED |
        FLAG_WINDOW_TOPMOST |
        FLAG_WINDOW_MOUSE_PASSTHROUGH
    );

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Desktop Pet");
    SetTargetFPS(60);
    init_body();
    init_eyes();
}

static void update() {
    update_body();
    update_eyes();
}

static void draw() {
    BeginDrawing();
    ClearBackground(BLANK);

    draw_body();
    draw_eyes();

    EndDrawing();
}

static void destroy() {
    destroy_body();
    destroy_eyes();
    CloseWindow();
}

int main() {
    Listener listener;

    init();

    while (!WindowShouldClose()){
        update();
        draw();
    }

    destroy();
    return 0;
}
