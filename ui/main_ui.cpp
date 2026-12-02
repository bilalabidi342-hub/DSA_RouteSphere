
#include "raylib.h"

int main()
{
    InitWindow(1100, 700, "RouteSphere - School Bus Route Management");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(0, 0, 1100, 70, DARKBLUE);
        DrawText("RouteSphere", 30, 20, 30, WHITE);

        DrawRectangle(0, 70, 230, 630, LIGHTGRAY);

        DrawText("Dashboard", 30, 120, 22, DARKBLUE);
        DrawText("Students", 30, 180, 22, DARKGRAY);
        DrawText("Buses", 30, 240, 22, DARKGRAY);
        DrawText("Routes", 30, 300, 22, DARKGRAY);
        DrawText("Accounts", 30, 360, 22, DARKGRAY);

        DrawText("Welcome to RouteSphere", 280, 120, 30, DARKBLUE);
        DrawText("School Bus Route Management System", 280, 170, 20, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
