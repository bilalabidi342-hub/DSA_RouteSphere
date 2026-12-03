
#include "raylib.h"
#include "../core/students/student_manager.h"
#include <string>
#include <cstring>
#include <cstdlib>
#include <vector>
using namespace std;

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

void DrawDashboardCard(int x, int y, const char* title, const char* value)
{
    Rectangle card = {(float)x, (float)y, 170, 120};

    DrawRectangleRounded(card, 0.15f, 10, Color{235, 242, 250, 255});
    DrawRectangleRoundedLines(card, 0.15f, 10, Color{180, 195, 210, 255});

    DrawText(title, x + 15, y + 22, 18, DARKGRAY);
    DrawText(value, x + 15, y + 62, 30, DARKBLUE);
}

void HandleTextInput(char* text, int maxLength)
{
    int length = strlen(text);
    int key = GetCharPressed();

    while (key > 0)
    {
        if (key >= 32 && key <= 125 && length < maxLength)
        {
            text[length] = (char)key;
            length++;
            text[length] = '\0';
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && length > 0)
        text[length - 1] = '\0';
}

void DrawInputBox(Rectangle bounds, const char* label, const char* value, bool active)
{
    DrawText(label, bounds.x, bounds.y - 25, 18, DARKGRAY);

    DrawRectangleRec(bounds, WHITE);
    DrawRectangleLinesEx(bounds, 2, active ? BLUE : LIGHTGRAY);

    DrawText(value, bounds.x + 10, bounds.y + 10, 18, DARKGRAY);
}

bool DrawActionButton(Rectangle bounds, const char* text, Color color = DARKBLUE)
{
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, bounds);

    DrawRectangleRounded(
        bounds,
        0.2f,
        8,
        hover ? Color{35, 100, 170, 255} : color
    );

    DrawText(text, bounds.x + 15, bounds.y + 10, 18, WHITE);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int main()
{
    InitWindow(1100, 700, "RouteSphere - School Bus Route Management");
    SetTargetFPS(60);

    Page currentPage = DASHBOARD;

    StudentManager studentManager;

    char idInput[20] = "";
    char nameInput[50] = "";
    char classInput[30] = "";
    char pickupInput[50] = "";
    char deleteInput[20] = "";

    bool idActive = false;
    bool nameActive = false;
    bool classActive = false;
    bool pickupActive = false;
    bool deleteActive = false;

    string message = "";
    Color messageColor = DARKGREEN;

    while (!WindowShouldClose())
    {
        if (idActive)
            HandleTextInput(idInput, 19);

        if (nameActive)
            HandleTextInput(nameInput, 49);

        if (classActive)
            HandleTextInput(classInput, 29);

        if (pickupActive)
            HandleTextInput(pickupInput, 49);

        if (deleteActive)
            HandleTextInput(deleteInput, 19);

        BeginDrawing();

        ClearBackground(Color{245, 247, 250, 255});

        DrawRectangle(0, 0, 1100, 70, DARKBLUE);
        DrawText("RouteSphere", 30, 20, 30, WHITE);

        DrawRectangle(0, 70, 230, 630, Color{235, 239, 244, 255});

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
            {
                DrawText("Welcome to RouteSphere", 280, 150, 30, DARKBLUE);
                DrawText("School Bus Route Management System", 280, 195, 20, DARKGRAY);

                DrawDashboardCard(280, 260, "Total Students", TextFormat("%d", studentManager.getTotalStudents()));
                DrawDashboardCard(480, 260, "Total Buses", "12");
                DrawDashboardCard(680, 260, "Total Routes", "18");
                DrawDashboardCard(880, 260, "Active Accounts", "8");

                break;
            }

            case STUDENTS:
            {
                DrawText("Student Management", 280, 135, 28, DARKBLUE);
                DrawText("Add and manage student records", 280, 170, 18, DARKGRAY);

                DrawText("Add New Student", 280, 215, 22, DARKBLUE);

                Rectangle idBox = {280, 265, 150, 40};
                Rectangle nameBox = {450, 265, 200, 40};
                Rectangle classBox = {670, 265, 140, 40};
                Rectangle pickupBox = {830, 265, 220, 40};

                DrawInputBox(idBox, "Student ID", idInput, idActive);
                DrawInputBox(nameBox, "Student Name", nameInput, nameActive);
                DrawInputBox(classBox, "Class", classInput, classActive);
                DrawInputBox(pickupBox, "Pickup Point", pickupInput, pickupActive);

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    Vector2 mouse = GetMousePosition();

                    idActive = CheckCollisionPointRec(mouse, idBox);
                    nameActive = CheckCollisionPointRec(mouse, nameBox);
                    classActive = CheckCollisionPointRec(mouse, classBox);
                    pickupActive = CheckCollisionPointRec(mouse, pickupBox);
                    deleteActive = false;
                }

                if (DrawActionButton({280, 325, 150, 40}, "Add Student"))
                {
                    int id = atoi(idInput);

                    if (id <= 0 || strlen(nameInput) == 0 ||
                        strlen(classInput) == 0 || strlen(pickupInput) == 0)
                    {
                        message = "Please fill in all fields correctly.";
                        messageColor = RED;
                    }
                    else
                    {
                        Student student(id, nameInput, classInput, pickupInput);

                        if (studentManager.addStudent(student))
                        {
                            message = "Student added successfully.";
                            messageColor = DARKGREEN;

                            idInput[0] = '\0';
                            nameInput[0] = '\0';
                            classInput[0] = '\0';
                            pickupInput[0] = '\0';
                        }
                        else
                        {
                            message = "Student ID already exists.";
                            messageColor = RED;
                        }
                    }
                }

                DrawText(message.c_str(), 450, 335, 18, messageColor);

                DrawLine(280, 385, 1050, 385, LIGHTGRAY);

                DrawText("Delete Student", 280, 405, 22, DARKBLUE);

                Rectangle deleteBox = {280, 455, 200, 40};

                DrawInputBox(deleteBox, "Enter Student ID", deleteInput, deleteActive);

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    Vector2 mouse = GetMousePosition();

                    if (CheckCollisionPointRec(mouse, deleteBox))
                    {
                        deleteActive = true;
                        idActive = false;
                        nameActive = false;
                        classActive = false;
                        pickupActive = false;
                    }
                }

                if (DrawActionButton({510, 455, 130, 40}, "Delete", RED))
                {
                    int id = atoi(deleteInput);

                    if (id <= 0 || strlen(deleteInput) == 0)
                    {
                        message = "Enter a valid student ID.";
                        messageColor = RED;
                    }
                    else if (studentManager.deleteStudent(id))
                    {
                        message = "Student deleted successfully.";
                        messageColor = DARKGREEN;
                        deleteInput[0] = '\0';
                    }
                    else
                    {
                        message = "Student not found.";
                        messageColor = RED;
                    }
                }

                DrawLine(280, 520, 1050, 520, LIGHTGRAY);

                DrawText("Student Records", 280, 535, 22, DARKBLUE);

                DrawText("ID", 280, 575, 18, DARKGRAY);
                DrawText("Name", 370, 575, 18, DARKGRAY);
                DrawText("Class", 590, 575, 18, DARKGRAY);
                DrawText("Pickup Point", 700, 575, 18, DARKGRAY);

                DrawLine(280, 600, 1050, 600, LIGHTGRAY);

                const vector<Student>& students = studentManager.getStudents();

                int y = 610;

                for (int i = 0; i < students.size() && i < 2; i++)
                {
                    DrawText(TextFormat("%d", students[i].getId()), 280, y, 16, DARKGRAY);
                    DrawText(students[i].getName().c_str(), 370, y, 16, DARKGRAY);
                    DrawText(students[i].getClassName().c_str(), 590, y, 16, DARKGRAY);
                    DrawText(students[i].getPickupPoint().c_str(), 700, y, 16, DARKGRAY);

                    y += 30;
                }

                if (students.empty())
                    DrawText("No student records found.", 280, 610, 17, GRAY);

                break;
            }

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
