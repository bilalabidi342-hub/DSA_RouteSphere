#include "raylib.h"

int main() {
    InitWindow(1100, 700, "School Bus - Raylib test");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Raylib works", 20, 20, 30, DARKGREEN);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}