#include "raylib.h"
#include "pet.hxx"
#include "listener.hxx"

extern const int WINDOW_WIDTH = 400;
extern const int WINDOW_HEIGHT = 400;

static void init() {
    SetConfigFlags(
        FLAG_WINDOW_TRANSPARENT |
        FLAG_WINDOW_TOPMOST
    );

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Heihei");
    SetExitKey(-1);
    SetTraceLogLevel(LOG_WARNING);
    SetTargetFPS(30);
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
        //     // DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
