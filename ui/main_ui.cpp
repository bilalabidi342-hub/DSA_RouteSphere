
#include "raylib.h"
#include "../core/students/student_manager.h"
#include "../core/accounts/account_manager.h"
#include "../core/fleet/bus_manager.h"

#include <string>
#include <cstring>
#include <cstdlib>
#include <vector>

using namespace std;

void DrawNavButton(Rectangle rect, const char* text, bool active)
{
    Color color = active ? Color{55, 100, 170, 255}
                         : Color{35, 40, 55, 255};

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

void DrawInputBox(Rectangle rect, const char* label,
                  const char* value, bool active)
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
    BusManager busManager;

    busManager.loadFromFile("buses.txt");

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

    char busIdInput[20] = "";
    char registrationInput[40] = "";
    char capacityInput[20] = "";
    char driverInput[20] = "";
    char busSearchInput[20] = "";
    char busDeleteInput[20] = "";
    char assignBusInput[20] = "";
    char newDriverInput[20] = "";
    char availabilityBusInput[20] = "";

    bool busIdActive = false;
    bool registrationActive = false;
    bool capacityActive = false;
    bool driverActive = false;
    bool busSearchActive = false;
    bool busDeleteActive = false;
    bool assignBusActive = false;
    bool newDriverActive = false;
    bool availabilityBusActive = false;

    string busMessage = "";
    Color busMessageColor = GREEN;

    int availabilityStatus = 1;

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
                        strlen(classInput) == 0 ||
                        strlen(pickupInput) == 0)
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
                        strlen(passwordInput) == 0 ||
                        strlen(roleInput) == 0)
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

            if (currentPage == BUSES)
            {
                busIdActive = false;
                registrationActive = false;
                capacityActive = false;
                driverActive = false;
                busSearchActive = false;
                busDeleteActive = false;
                assignBusActive = false;
                newDriverActive = false;
                availabilityBusActive = false;

                if (CheckCollisionPointRec(mouse, {280, 220, 110, 35}))
                    busIdActive = true;

                if (CheckCollisionPointRec(mouse, {410, 220, 170, 35}))
                    registrationActive = true;

                if (CheckCollisionPointRec(mouse, {600, 220, 110, 35}))
                    capacityActive = true;

                if (CheckCollisionPointRec(mouse, {730, 220, 120, 35}))
                    driverActive = true;

                if (CheckCollisionPointRec(mouse, {280, 330, 100, 35}))
                    busSearchActive = true;

                if (CheckCollisionPointRec(mouse, {280, 420, 100, 35}))
                    busDeleteActive = true;

                if (CheckCollisionPointRec(mouse, {520, 420, 100, 35}))
                    assignBusActive = true;

                if (CheckCollisionPointRec(mouse, {650, 420, 120, 35}))
                    newDriverActive = true;

                if (CheckCollisionPointRec(mouse, {910, 420, 100, 35}))
                    availabilityBusActive = true;

                if (CheckCollisionPointRec(mouse, {880, 220, 120, 35}))
                {
                    int id = atoi(busIdInput);
                    int capacity = atoi(capacityInput);
                    int driverId = atoi(driverInput);

                    if (id <= 0 || strlen(registrationInput) == 0 ||
                        capacity <= 0 || driverId < -1)
                    {
                        busMessage = "Enter valid bus details.";
                        busMessageColor = RED;
                    }
                    else
                    {
                        Bus bus(id, registrationInput, capacity, driverId);

                        if (busManager.addBus(bus))
                        {
                            if (busManager.saveToFile("buses.txt"))
                            {
                                busMessage = "Bus added successfully.";
                                busMessageColor = GREEN;
                            }
                            else
                            {
                                busManager.removeBus(id);
                                busMessage = "Could not save bus record.";
                                busMessageColor = RED;
                            }

                            busIdInput[0] = '\0';
                            registrationInput[0] = '\0';
                            capacityInput[0] = '\0';
                            driverInput[0] = '\0';
                        }
                        else
                        {
                            busMessage = "Duplicate ID or registration.";
                            busMessageColor = RED;
                        }
                    }
                }

                if (CheckCollisionPointRec(mouse, {400, 330, 110, 35}))
                {
                    int id = atoi(busSearchInput);
                    Bus* bus = busManager.findBus(id);

                    if (id > 0 && bus != nullptr)
                    {
                        busMessage = "Bus found: " +
                            bus->getRegistrationNumber() +
                            " | Capacity: " +
                            to_string(bus->getCapacity()) +
                            " | Driver: " +
                            to_string(bus->getDriverId()) +
                            " | " +
                            (bus->isAvailable() ? "Available" : "Unavailable");

                        busMessageColor = GREEN;
                    }
                    else
                    {
                        busMessage = "Bus not found.";
                        busMessageColor = RED;
                    }
                }

                if (CheckCollisionPointRec(mouse, {400, 420, 100, 35}))
                {
                    int id = atoi(busDeleteInput);

                    if (id > 0 && busManager.removeBus(id))
                    {
                        if (busManager.saveToFile("buses.txt"))
                        {
                            busMessage = "Bus removed successfully.";
                            busMessageColor = GREEN;
                        }
                        else
                        {
                            busMessage = "Could not save changes.";
                            busMessageColor = RED;
                        }

                        busDeleteInput[0] = '\0';
                    }
                    else
                    {
                        busMessage = "Bus not found.";
                        busMessageColor = RED;
                    }
                }

                if (CheckCollisionPointRec(mouse, {790, 420, 100, 35}))
                {
                    int busId = atoi(assignBusInput);
                    int driverId = atoi(newDriverInput);

                    if (busId > 0 && driverId > 0 &&
                        busManager.assignDriver(busId, driverId))
                    {
                        if (busManager.saveToFile("buses.txt"))
                        {
                            busMessage = "Driver assigned successfully.";
                            busMessageColor = GREEN;
                        }
                        else
                        {
                            busMessage = "Could not save changes.";
                            busMessageColor = RED;
                        }

                        assignBusInput[0] = '\0';
                        newDriverInput[0] = '\0';
                    }
                    else
                    {
                        busMessage = "Invalid bus ID or driver ID.";
                        busMessageColor = RED;
                    }
                }

                if (CheckCollisionPointRec(mouse, {1020, 420, 70, 35}))
                {
                    int busId = atoi(availabilityBusInput);

                    Bus* bus = busManager.findBus(busId);

                    if (bus != nullptr)
                    {
                        availabilityStatus = bus->isAvailable() ? 0 : 1;

                        if (busManager.updateAvailability(busId,
                                                         availabilityStatus == 1))
                        {
                            if (busManager.saveToFile("buses.txt"))
                            {
                                busMessage = "Availability updated.";
                                busMessageColor = GREEN;
                            }
                            else
                            {
                                busMessage = "Could not save changes.";
                                busMessageColor = RED;
                            }

                            availabilityBusInput[0] = '\0';
                        }
                    }
                    else
                    {
                        busMessage = "Bus not found.";
                        busMessageColor = RED;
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

        if (currentPage == BUSES)
        {
            HandleTextInput(busIdInput, sizeof(busIdInput), busIdActive);
            HandleTextInput(registrationInput, sizeof(registrationInput), registrationActive);
            HandleTextInput(capacityInput, sizeof(capacityInput), capacityActive);
            HandleTextInput(driverInput, sizeof(driverInput), driverActive);
            HandleTextInput(busSearchInput, sizeof(busSearchInput), busSearchActive);
            HandleTextInput(busDeleteInput, sizeof(busDeleteInput), busDeleteActive);
            HandleTextInput(assignBusInput, sizeof(assignBusInput), assignBusActive);
            HandleTextInput(newDriverInput, sizeof(newDriverInput), newDriverActive);
            HandleTextInput(availabilityBusInput, sizeof(availabilityBusInput), availabilityBusActive);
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
                              "Total Buses",
                              busManager.getTotalBuses());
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
            DrawText("Bus Management", 280, 120, 28, WHITE);

            DrawText("Add Bus", 280, 165, 20, SKYBLUE);

            DrawInputBox({280, 220, 110, 35}, "Bus ID",
                         busIdInput, busIdActive);

            DrawInputBox({410, 220, 170, 35}, "Registration",
                         registrationInput, registrationActive);

            DrawInputBox({600, 220, 110, 35}, "Capacity",
                         capacityInput, capacityActive);

            DrawInputBox({730, 220, 120, 35}, "Driver ID (-1 = none)",
                         driverInput, driverActive);

            DrawActionButton({880, 220, 120, 35}, "Add Bus", DARKGREEN);

            DrawText("Search Bus", 280, 275, 16, LIGHTGRAY);
            DrawInputBox({280, 330, 100, 35}, "Bus ID",
                         busSearchInput, busSearchActive);

            DrawActionButton({400, 330, 110, 35}, "Search", DARKBLUE);

            DrawText("Delete Bus", 280, 370, 18, LIGHTGRAY);
            DrawInputBox({280, 420, 100, 35}, "Bus ID",
                         busDeleteInput, busDeleteActive);

            DrawActionButton({400, 420, 100, 35}, "Remove", MAROON);

            DrawText("Assign Driver", 520, 370, 18, LIGHTGRAY);
            DrawInputBox({520, 420, 100, 35}, "Bus ID",
                         assignBusInput, assignBusActive);

            DrawInputBox({650, 420, 120, 35}, "New Driver ID",
                         newDriverInput, newDriverActive);

            DrawActionButton({790, 420, 100, 35}, "Assign", DARKBLUE);

            DrawText("Toggle Availability", 910, 370, 16, LIGHTGRAY);
            DrawInputBox({910, 420, 100, 35}, "Bus ID",
                         availabilityBusInput, availabilityBusActive);

            DrawActionButton({1020, 420, 70, 35}, "Toggle", DARKBLUE);

            DrawText(busMessage.c_str(), 280, 475, 16, busMessageColor);

            DrawLine(280, 505, 1080, 505, DARKGRAY);

            DrawText("Bus Records", 280, 520, 20, WHITE);

            DrawText("ID", 285, 555, 16, SKYBLUE);
            DrawText("Registration", 350, 555, 16, SKYBLUE);
            DrawText("Capacity", 540, 555, 16, SKYBLUE);
            DrawText("Driver", 650, 555, 16, SKYBLUE);
            DrawText("Availability", 760, 555, 16, SKYBLUE);

            DrawLine(280, 575, 1080, 575, DARKGRAY);

            for (int i = 0; i < busManager.getTotalBuses() && i < 3; i++)
            {
                Bus* bus = busManager.getBusAt(i);

                if (bus != nullptr)
                {
                    int y = 585 + i * 35;

                    DrawText(TextFormat("%d", bus->getId()),
                             285, y, 15, WHITE);

                    DrawText(bus->getRegistrationNumber().c_str(),
                             350, y, 15, WHITE);

                    DrawText(TextFormat("%d", bus->getCapacity()),
                             540, y, 15, WHITE);

                    DrawText(TextFormat("%d", bus->getDriverId()),
                             650, y, 15, WHITE);

                    DrawText(bus->isAvailable() ? "Available" : "Unavailable",
                             760, y, 15,
                             bus->isAvailable() ? GREEN : RED);
                }
            }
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
