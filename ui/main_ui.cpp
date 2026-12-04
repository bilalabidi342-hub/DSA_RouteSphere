
#include "raylib.h"
#include "../core/students/student_manager.h"
#include "../core/accounts/account_manager.h"
#include <string>
#include <cstring>
#include <cstdlib>
#include <vector>
using namespace std;

void DrawNavButton(Rectangle rect, const char* text, bool active)
{
    Color color = active ? Color{55, 100, 170, 255} : Color{35, 40, 55, 255};

    DrawRectangleRec(rect, color);
    DrawText(text, rect.x + 20, rect.y + 15, 20, WHITE);
}

void DrawDashboardCard(Rectangle rect, const char* title, int value)
{
    DrawRectangleRec(rect, Color{40, 48, 65, 255});
    DrawText(title, rect.x + 20, rect.y + 20, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", value), rect.x + 20, rect.y + 60, 35, WHITE);
}

void HandleTextInput(char* buffer, int size, bool active)
{
    if (!active)
        return;

    int key = GetCharPressed();

    while (key > 0)
    {
        int length = strlen(buffer);

        if (key >= 32 && key <= 125 && length < size - 1)
        {
            buffer[length] = (char)key;
            buffer[length + 1] = '\0';
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        int length = strlen(buffer);

        if (length > 0)
            buffer[length - 1] = '\0';
    }
}

void DrawInputBox(Rectangle rect, const char* label, const char* value, bool active)
{
    DrawText(label, rect.x, rect.y - 25, 16, LIGHTGRAY);

    DrawRectangleRec(rect, Color{35, 40, 55, 255});
    DrawRectangleLinesEx(rect, 2, active ? SKYBLUE : DARKGRAY);

    DrawText(value, rect.x + 10, rect.y + 12, 18, WHITE);
}

void DrawActionButton(Rectangle rect, const char* text, Color color)
{
    DrawRectangleRec(rect, color);
    DrawText(text, rect.x + 15, rect.y + 10, 18, WHITE);
}

enum Page
{
    DASHBOARD,
    STUDENTS,
    BUSES,
    ROUTES,
    ACCOUNTS
};

int main()
{
    InitWindow(1100, 700, "RouteSphere - School Bus Management System");
    SetTargetFPS(60);

    StudentManager studentManager;
    AccountManager accountManager;

    Page currentPage = DASHBOARD;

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

    string studentMessage = "";
    Color studentMessageColor = GREEN;

    char accountIdInput[20] = "";
    char usernameInput[50] = "";
    char passwordInput[50] = "";
    char roleInput[20] = "";
    char accountDeleteInput[20] = "";

    bool accountIdActive = false;
    bool usernameActive = false;
    bool passwordActive = false;
    bool roleActive = false;
    bool accountDeleteActive = false;

    string accountMessage = "";
    Color accountMessageColor = GREEN;

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        Rectangle dashboardButton = {20, 130, 220, 50};
        Rectangle studentsButton = {20, 190, 220, 50};
        Rectangle busesButton = {20, 250, 220, 50};
        Rectangle routesButton = {20, 310, 220, 50};
        Rectangle accountsButton = {20, 370, 220, 50};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointRec(mouse, dashboardButton))
                currentPage = DASHBOARD;

            if (CheckCollisionPointRec(mouse, studentsButton))
                currentPage = STUDENTS;

            if (CheckCollisionPointRec(mouse, busesButton))
                currentPage = BUSES;

            if (CheckCollisionPointRec(mouse, routesButton))
                currentPage = ROUTES;

            if (CheckCollisionPointRec(mouse, accountsButton))
                currentPage = ACCOUNTS;

            if (currentPage == STUDENTS)
            {
                idActive = false;
                nameActive = false;
                classActive = false;
                pickupActive = false;
                deleteActive = false;

                if (CheckCollisionPointRec(mouse, {280, 265, 130, 40}))
                    idActive = true;

                if (CheckCollisionPointRec(mouse, {430, 265, 180, 40}))
                    nameActive = true;

                if (CheckCollisionPointRec(mouse, {630, 265, 150, 40}))
                    classActive = true;

                if (CheckCollisionPointRec(mouse, {800, 265, 220, 40}))
                    pickupActive = true;

                if (CheckCollisionPointRec(mouse, {280, 455, 200, 40}))
                    deleteActive = true;

                if (CheckCollisionPointRec(mouse, {280, 325, 120, 40}))
                {
                    int id = atoi(idInput);

                    if (id <= 0 || strlen(nameInput) == 0 ||
                        strlen(classInput) == 0 || strlen(pickupInput) == 0)
                    {
                        studentMessage = "Please fill all fields correctly.";
                        studentMessageColor = RED;
                    }
                    else if (studentManager.addStudent(
                        Student(id, nameInput, classInput, pickupInput)))
                    {
                        studentMessage = "Student added successfully.";
                        studentMessageColor = GREEN;

                        idInput[0] = '\0';
                        nameInput[0] = '\0';
                        classInput[0] = '\0';
                        pickupInput[0] = '\0';
                    }
                    else
                    {
                        studentMessage = "Student ID already exists.";
                        studentMessageColor = RED;
                    }
                }

                if (CheckCollisionPointRec(mouse, {510, 455, 120, 40}))
                {
                    int id = atoi(deleteInput);

                    if (id > 0 && studentManager.deleteStudent(id))
                    {
                        studentMessage = "Student deleted successfully.";
                        studentMessageColor = GREEN;
                        deleteInput[0] = '\0';
                    }
                    else
                    {
                        studentMessage = "Student not found.";
                        studentMessageColor = RED;
                    }
                }
            }

            if (currentPage == ACCOUNTS)
            {
                accountIdActive = false;
                usernameActive = false;
                passwordActive = false;
                roleActive = false;
                accountDeleteActive = false;

                if (CheckCollisionPointRec(mouse, {280, 265, 130, 40}))
                    accountIdActive = true;

                if (CheckCollisionPointRec(mouse, {430, 265, 180, 40}))
                    usernameActive = true;

                if (CheckCollisionPointRec(mouse, {630, 265, 180, 40}))
                    passwordActive = true;

                if (CheckCollisionPointRec(mouse, {830, 265, 150, 40}))
                    roleActive = true;

                if (CheckCollisionPointRec(mouse, {280, 455, 200, 40}))
                    accountDeleteActive = true;

                if (CheckCollisionPointRec(mouse, {280, 325, 140, 40}))
                {
                    int id = atoi(accountIdInput);

                    if (id <= 0 || strlen(usernameInput) == 0 ||
                        strlen(passwordInput) == 0 || strlen(roleInput) == 0)
                    {
                        accountMessage = "Please fill all fields.";
                        accountMessageColor = RED;
                    }
                    else if (strcmp(roleInput, "Admin") != 0 &&
                             strcmp(roleInput, "Staff") != 0)
                    {
                        accountMessage = "Role must be Admin or Staff.";
                        accountMessageColor = RED;
                    }
                    else if (accountManager.addAccount(
                        Account(id, usernameInput, passwordInput, roleInput)))
                    {
                        accountMessage = "Account added successfully.";
                        accountMessageColor = GREEN;

                        accountIdInput[0] = '\0';
                        usernameInput[0] = '\0';
                        passwordInput[0] = '\0';
                        roleInput[0] = '\0';
                    }
                    else
                    {
                        accountMessage = "ID or username already exists.";
                        accountMessageColor = RED;
                    }
                }

                if (CheckCollisionPointRec(mouse, {510, 455, 120, 40}))
                {
                    int id = atoi(accountDeleteInput);

                    if (id > 0 && accountManager.deleteAccount(id))
                    {
                        accountMessage = "Account deleted successfully.";
                        accountMessageColor = GREEN;
                        accountDeleteInput[0] = '\0';
                    }
                    else
                    {
                        accountMessage = "Account not found.";
                        accountMessageColor = RED;
                    }
                }
            }
        }

        if (currentPage == STUDENTS)
        {
            HandleTextInput(idInput, sizeof(idInput), idActive);
            HandleTextInput(nameInput, sizeof(nameInput), nameActive);
            HandleTextInput(classInput, sizeof(classInput), classActive);
            HandleTextInput(pickupInput, sizeof(pickupInput), pickupActive);
            HandleTextInput(deleteInput, sizeof(deleteInput), deleteActive);
        }

        if (currentPage == ACCOUNTS)
        {
            HandleTextInput(accountIdInput, sizeof(accountIdInput), accountIdActive);
            HandleTextInput(usernameInput, sizeof(usernameInput), usernameActive);
            HandleTextInput(passwordInput, sizeof(passwordInput), passwordActive);
            HandleTextInput(roleInput, sizeof(roleInput), roleActive);
            HandleTextInput(accountDeleteInput, sizeof(accountDeleteInput), accountDeleteActive);
        }

        BeginDrawing();
        ClearBackground(Color{25, 30, 43, 255});

        DrawRectangle(0, 0, 260, 700, Color{30, 36, 52, 255});

        DrawText("RouteSphere", 30, 35, 30, WHITE);
        DrawText("Management System", 30, 75, 16, LIGHTGRAY);

        DrawNavButton(dashboardButton, "Dashboard", currentPage == DASHBOARD);
        DrawNavButton(studentsButton, "Students", currentPage == STUDENTS);
        DrawNavButton(busesButton, "Buses", currentPage == BUSES);
        DrawNavButton(routesButton, "Routes", currentPage == ROUTES);
        DrawNavButton(accountsButton, "Accounts", currentPage == ACCOUNTS);

        if (currentPage == DASHBOARD)
        {
            DrawText("Dashboard", 290, 130, 32, WHITE);
            DrawText("System Overview", 290, 175, 18, LIGHTGRAY);

            DrawDashboardCard({290, 240, 220, 130},
                              "Total Students",
                              studentManager.getTotalStudents());

            DrawDashboardCard({540, 240, 220, 130},
                              "Total Accounts",
                              accountManager.getTotalAccounts());

            DrawDashboardCard({790, 240, 220, 130},
                              "Total Buses", 0);
        }

        else if (currentPage == STUDENTS)
        {
            DrawText("Student Management", 280, 135, 30, WHITE);
            DrawText("Add Student", 280, 215, 22, WHITE);

            DrawInputBox({280, 265, 130, 40}, "Student ID", idInput, idActive);
            DrawInputBox({430, 265, 180, 40}, "Name", nameInput, nameActive);
            DrawInputBox({630, 265, 150, 40}, "Class", classInput, classActive);
            DrawInputBox({800, 265, 220, 40}, "Pickup Point", pickupInput, pickupActive);

            DrawActionButton({280, 325, 120, 40}, "Add", DARKGREEN);

            DrawText(studentMessage.c_str(), 420, 335, 16, studentMessageColor);

            DrawLine(280, 385, 1050, 385, DARKGRAY);

            DrawText("Delete Student", 280, 405, 22, WHITE);
            DrawInputBox({280, 455, 200, 40}, "Student ID", deleteInput, deleteActive);
            DrawActionButton({510, 455, 120, 40}, "Delete", MAROON);

            DrawLine(280, 520, 1050, 520, DARKGRAY);

            DrawText("Student Records", 280, 535, 22, WHITE);

            DrawText("ID", 290, 575, 18, SKYBLUE);
            DrawText("Name", 410, 575, 18, SKYBLUE);
            DrawText("Class", 650, 575, 18, SKYBLUE);
            DrawText("Pickup Point", 790, 575, 18, SKYBLUE);

            DrawLine(280, 600, 1050, 600, DARKGRAY);

            const vector<Student>& students = studentManager.getStudents();

            for (int i = 0; i < students.size() && i < 2; i++)
            {
                int y = 610 + i * 35;

                DrawText(TextFormat("%d", students[i].getId()),
                         290, y, 16, WHITE);

                DrawText(students[i].getName().c_str(),
                         410, y, 16, WHITE);

                DrawText(students[i].getClassName().c_str(),
                         650, y, 16, WHITE);

                DrawText(students[i].getPickupPoint().c_str(),
                         790, y, 16, WHITE);
            }
        }

        else if (currentPage == ACCOUNTS)
        {
            DrawText("Account Management", 280, 135, 30, WHITE);
            DrawText("Add Account", 280, 215, 22, WHITE);

            DrawInputBox({280, 265, 130, 40}, "Account ID",
                         accountIdInput, accountIdActive);

            DrawInputBox({430, 265, 180, 40}, "Username",
                         usernameInput, usernameActive);

            string maskedPassword(strlen(passwordInput), '*');

            DrawInputBox({630, 265, 180, 40}, "Password",
                         maskedPassword.c_str(), passwordActive);

            DrawInputBox({830, 265, 150, 40}, "Role (Admin/Staff)",
                         roleInput, roleActive);

            DrawActionButton({280, 325, 140, 40}, "Add Account", DARKGREEN);

            DrawText(accountMessage.c_str(), 440, 335, 16,
                     accountMessageColor);

            DrawLine(280, 385, 1050, 385, DARKGRAY);

            DrawText("Delete Account", 280, 405, 22, WHITE);

            DrawInputBox({280, 455, 200, 40}, "Account ID",
                         accountDeleteInput, accountDeleteActive);

            DrawActionButton({510, 455, 120, 40}, "Delete", MAROON);

            DrawLine(280, 520, 1050, 520, DARKGRAY);

            DrawText("Account Records", 280, 535, 22, WHITE);

            DrawText("ID", 290, 575, 18, SKYBLUE);
            DrawText("Username", 430, 575, 18, SKYBLUE);
            DrawText("Role", 700, 575, 18, SKYBLUE);

            DrawLine(280, 600, 1050, 600, DARKGRAY);

            const vector<Account>& accounts = accountManager.getAccounts();

            for (int i = 0; i < accounts.size() && i < 2; i++)
            {
                int y = 610 + i * 35;

                DrawText(TextFormat("%d", accounts[i].getId()),
                         290, y, 16, WHITE);

                DrawText(accounts[i].getUsername().c_str(),
                         430, y, 16, WHITE);

                DrawText(accounts[i].getRole().c_str(),
                         700, y, 16, WHITE);
            }
        }

        else if (currentPage == BUSES)
        {
            DrawText("Bus Management", 280, 135, 30, WHITE);
            DrawText("Coming Soon", 280, 200, 22, LIGHTGRAY);
        }

        else if (currentPage == ROUTES)
        {
            DrawText("Route Management", 280, 135, 30, WHITE);
            DrawText("Coming Soon", 280, 200, 22, LIGHTGRAY);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
