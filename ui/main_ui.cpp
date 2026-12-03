
#include "raylib.h"

enum Page
{
    DASHBOARD,
    STUDENTS,
    BUSES,
    ROUTES,
    ACCOUNTS
};

bool DrawNavButton(Rectangle bounds, const char* text, bool active)
{
    Vector2 mouse = GetMousePosition();

    bool hover = CheckCollisionPointRec(mouse, bounds);

    if (active)
        DrawRectangleRec(bounds, Color{35, 100, 170, 255});
    else if (hover)
        DrawRectangleRec(bounds, Color{220, 230, 240, 255});

    Color textColor = active ? WHITE : DARKGRAY;

    DrawText(text, bounds.x + 15, bounds.y + 12, 20, textColor);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int main()
{
    InitWindow(1100, 700, "RouteSphere - School Bus Route Management");
    SetTargetFPS(60);

    Page currentPage = DASHBOARD;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(0, 0, 1100, 70, DARKBLUE);
        DrawText("RouteSphere", 30, 20, 30, WHITE);

        DrawRectangle(0, 70, 230, 630, LIGHTGRAY);

        if (DrawNavButton({15, 100, 200, 45}, "Dashboard", currentPage == DASHBOARD))
            currentPage = DASHBOARD;

        if (DrawNavButton({15, 155, 200, 45}, "Students", currentPage == STUDENTS))
            currentPage = STUDENTS;

        if (DrawNavButton({15, 210, 200, 45}, "Buses", currentPage == BUSES))
            currentPage = BUSES;

        if (DrawNavButton({15, 265, 200, 45}, "Routes", currentPage == ROUTES))
            currentPage = ROUTES;

        if (DrawNavButton({15, 320, 200, 45}, "Accounts", currentPage == ACCOUNTS))
            currentPage = ACCOUNTS;

        DrawText("RouteSphere Management", 280, 95, 25, DARKBLUE);

        switch (currentPage)
        {
            case DASHBOARD:
    DrawText("Welcome to RouteSphere", 280, 150, 30, DARKBLUE);
    DrawText("School Bus Route Management System", 280, 195, 20, DARKGRAY);

    DrawRectangle(280, 260, 170, 120, LIGHTGRAY);
    DrawText("Total Students", 295, 280, 18, DARKGRAY);
    DrawText("250", 295, 320, 30, DARKBLUE);

    DrawRectangle(480, 260, 170, 120, LIGHTGRAY);
    DrawText("Total Buses", 495, 280, 18, DARKGRAY);
    DrawText("12", 495, 320, 30, DARKBLUE);

    DrawRectangle(680, 260, 170, 120, LIGHTGRAY);
    DrawText("Total Routes", 695, 280, 18, DARKGRAY);
    DrawText("18", 695, 320, 30, DARKBLUE);

    DrawRectangle(880, 260, 170, 120, LIGHTGRAY);
    DrawText("Active Accounts", 895, 280, 18, DARKGRAY);
    DrawText("8", 895, 320, 30, DARKBLUE);
    break;

            case STUDENTS:
                DrawText("Students Management", 280, 160, 30, DARKBLUE);
                DrawText("Student section", 280, 205, 20, DARKGRAY);
                break;

            case BUSES:
                DrawText("Buses Management", 280, 160, 30, DARKBLUE);
                DrawText("Bus section", 280, 205, 20, DARKGRAY);
                break;

            case ROUTES:
                DrawText("Routes Management", 280, 160, 30, DARKBLUE);
                DrawText("Route section", 280, 205, 20, DARKGRAY);
                break;

            case ACCOUNTS:
                DrawText("Accounts Management", 280, 160, 30, DARKBLUE);
                DrawText("Account section", 280, 205, 20, DARKGRAY);
                break;
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
