#include "raylib.h"
#include "listener.hxx"
#include "pet.hxx"

extern const int WINDOW_WIDTH = 400;
extern const int WINDOW_HEIGHT = 400;

static void init() {
    SetConfigFlags(
        FLAG_WINDOW_TRANSPARENT |
        FLAG_WINDOW_TOPMOST
    );

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Desktop Pet");
    // SetTargetFPS(120);
}


int main() {
    Listener listener;

    init();
    Pet pet;

    while (!WindowShouldClose()){
        pet.update();

        BeginDrawing();
            ClearBackground(BLANK);
            pet.draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
