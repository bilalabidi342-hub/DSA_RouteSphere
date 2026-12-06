
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "../core/students/student_manager.h"
#include "../core/accounts/account_manager.h"
#include "../core/routing/RoutingEngine.h"

using namespace std;

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getInteger(string message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            clearInput();
            return value;
        }

        cout << "Invalid input. Enter a number.\n";
        clearInput();
    }
}

string getText(string message)
{
    string value;

    cout << message;
    getline(cin, value);

    return value;
}

void studentMenu(StudentManager& manager)
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT =====\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");

        if (choice == 1)
        {
            int id = getInteger("Enter student ID: ");
            string name = getText("Enter name: ");
            string className = getText("Enter class: ");
            string pickup = getText("Enter pickup point: ");

            if (manager.addStudent(Student(id, name, className, pickup)))
            {
                cout << "Student added successfully.\n";

                if (!manager.saveToFile("students.txt"))
                    cout << "Warning: Could not save student records.\n";
            }
            else
            {
                cout << "Student ID already exists.\n";
            }
        }
        else if (choice == 2)
        {
            manager.displayStudents();
        }
        else if (choice == 3)
        {
            int id = getInteger("Enter student ID: ");
            Student* student = manager.findStudent(id);

            if (student != nullptr)
            {
                cout << "\nID: " << student->getId();
                cout << "\nName: " << student->getName();
                cout << "\nClass: " << student->getClassName();
                cout << "\nPickup Point: " << student->getPickupPoint() << "\n";
            }
            else
            {
                cout << "Student not found.\n";
            }
        }
        else if (choice == 4)
        {
            int id = getInteger("Enter student ID: ");

            if (manager.deleteStudent(id))
            {
                cout << "Student deleted successfully.\n";

                if (!manager.saveToFile("students.txt"))
                    cout << "Warning: Could not save student records.\n";
            }
            else
            {
                cout << "Student not found.\n";
            }
        }
        else if (choice != 0)
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void accountMenu(AccountManager& manager)
{
    int choice;

    do
    {
        cout << "\n===== ACCOUNT MANAGEMENT =====\n";
        cout << "1. Add Account\n";
        cout << "2. View All Accounts\n";
        cout << "3. Search Account\n";
        cout << "4. Delete Account\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");

        if (choice == 1)
        {
            int id = getInteger("Enter account ID: ");
            string username = getText("Enter username: ");
            string password = getText("Enter password: ");
            string role = getText("Enter role: ");

            if (manager.addAccount(Account(id, username, password, role)))
            {
                cout << "Account added successfully.\n";

                if (!manager.saveToFile("accounts.txt"))
                    cout << "Warning: Could not save account records.\n";
            }
            else
            {
                cout << "Account ID or username already exists.\n";
            }
        }
        else if (choice == 2)
        {
            const vector<Account>& accounts = manager.getAccounts();

            if (accounts.empty())
            {
                cout << "No accounts found.\n";
            }
            else
            {
                for (const Account& account : accounts)
                {
                    cout << "\nID: " << account.getId();
                    cout << "\nUsername: " << account.getUsername();
                    cout << "\nRole: " << account.getRole();
                    cout << "\n-------------------------\n";
                }
            }
        }
        else if (choice == 3)
        {
            int id = getInteger("Enter account ID: ");
            Account* account = manager.findAccount(id);

            if (account != nullptr)
            {
                cout << "\nID: " << account->getId();
                cout << "\nUsername: " << account->getUsername();
                cout << "\nRole: " << account->getRole() << "\n";
            }
            else
            {
                cout << "Account not found.\n";
            }
        }
        else if (choice == 4)
        {
            int id = getInteger("Enter account ID: ");

            if (manager.deleteAccount(id))
            {
                cout << "Account deleted successfully.\n";

                if (!manager.saveToFile("accounts.txt"))
                    cout << "Warning: Could not save account records.\n";
            }
            else
            {
                cout << "Account not found.\n";
            }
        }
        else if (choice != 0)
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void saveRoutes(RoutingEngine& routing)
{
    if (!routing.saveToFile("routes.txt"))
    {
        cout << "Warning: Could not save routing records.\n";
    }
}

void routingMenu(RoutingEngine& routing)
{
    int choice;

    do
    {
        cout << "\n===== ROUTING MANAGEMENT =====\n";
        cout << "1. Add Stop\n";
        cout << "2. Add Road\n";
        cout << "3. Close Road\n";
        cout << "4. Reopen Road\n";
        cout << "5. View Total Stops\n";
        cout << "6. View All Stops and Roads\n";
        cout << "7. Find Shortest Path\n";
        cout << "8. Check Connectivity\n";
        cout << "9. Find Nearest Stop\n";
        cout << "10. Plan Route\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");

        if (choice == 1)
        {
            int id = getInteger("Enter stop ID: ");
            string name = getText("Enter stop name: ");
            int x = getInteger("Enter X coordinate: ");
            int y = getInteger("Enter Y coordinate: ");

            if (routing.addStop(id, name.c_str(), x, y))
            {
                cout << "Stop added successfully.\n";
                saveRoutes(routing);
            }
            else
            {
                cout << "Could not add stop. Check ID or name.\n";
            }
        }
        else if (choice == 2)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");
            int km = getInteger("Enter distance in km: ");

            if (routing.addRoad(a, b, km))
            {
                cout << "Road added successfully.\n";
                saveRoutes(routing);
            }
            else
            {
                cout << "Could not add road. Check stop IDs or distance.\n";
            }
        }
        else if (choice == 3)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");

            if (routing.closeRoad(a, b))
            {
                cout << "Road closed successfully.\n";
                saveRoutes(routing);
            }
            else
            {
                cout << "Road not found or could not be closed.\n";
            }
        }
        else if (choice == 4)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");

            if (routing.openRoad(a, b))
            {
                cout << "Road reopened successfully.\n";
                saveRoutes(routing);
            }
            else
            {
                cout << "Road not found or could not be reopened.\n";
            }
        }
        else if (choice == 5)
        {
            cout << "Total stops: " << routing.stopCount() << "\n";
        }
        else if (choice == 6)
        {
            if (routing.stopCount() == 0)
            {
                cout << "No stops found.\n";
            }
            else
            {
                cout << "\n===== ALL STOPS =====\n";

                for (int i = 0; i < routing.stopCount(); i++)
                {
                    int id, x, y;
                    char name[GRAPH_MAX_NAME];

                    if (routing.getStopAt(i, id, name, x, y))
                    {
                        cout << "\nID: " << id;
                        cout << "\nName: " << name;
                        cout << "\nCoordinates: (" << x << ", " << y << ")\n";
                    }
                }

                cout << "\n===== ALL ROADS =====\n";

                if (routing.roadCount() == 0)
                    cout << "No roads found.\n";

                for (int i = 0; i < routing.roadCount(); i++)
                {
                    int a, b, km;
                    bool closed;

                    if (routing.getRoad(i, a, b, km, closed))
                    {
                        cout << "\nStop " << a << " <-> Stop " << b;
                        cout << "\nDistance: " << km << " km";
                        cout << "\nStatus: " << (closed ? "CLOSED" : "OPEN");
                        cout << "\n-------------------------\n";
                    }
                }
            }
        }
        else if (choice == 7)
        {
            int from = getInteger("Enter starting stop ID: ");
            int to = getInteger("Enter destination stop ID: ");

            Path result = routing.shortestPath(from, to);

            if (result.found)
            {
                cout << "\n===== SHORTEST PATH =====\n";
                cout << "Route: ";

                for (int i = 0; i < result.len; i++)
                {
                    cout << result.stops[i];

                    if (i < result.len - 1)
                        cout << " -> ";
                }

                cout << "\nTotal distance: " << result.distance << " km\n";
            }
            else
            {
                cout << "No route found between these stops.\n";
                cout << "Check stop IDs and road connections.\n";
            }
        }
        else if (choice == 8)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");

            if (routing.isReachable(a, b))
                cout << "\nThese stops are connected through open roads.\n";
            else
                cout << "\nNo open-road connection exists between these stops.\n";
        }
        else if (choice == 9)
        {
            int fromStop = getInteger("Enter current stop ID: ");
            int n = getInteger("Enter number of candidate stops: ");

            if (n <= 0 || n > MAX_STOPS)
            {
                cout << "Invalid number of candidate stops.\n";
            }
            else
            {
                int candidates[MAX_STOPS];

                for (int i = 0; i < n; i++)
                {
                    candidates[i] = getInteger("Enter candidate stop ID: ");
                }

                int nearest = routing.nearestStop(fromStop, candidates, n);

                if (nearest != -1)
                {
                    Path result = routing.shortestPath(fromStop, nearest);

                    cout << "\n===== NEAREST STOP =====\n";
                    cout << "Nearest stop ID: " << nearest;
                    cout << "\nRoad distance: " << result.distance << " km\n";
                }
                else
                {
                    cout << "No reachable candidate stops were found.\n";
                }
            }
        }
        else if (choice == 10)
        {
            int depot = getInteger("Enter depot stop ID: ");
            int n = getInteger("Enter number of stops to visit: ");

            if (n <= 0 || n >= MAX_STOPS)
            {
                cout << "Enter a number between 1 and 63.\n";
            }
            else
            {
                int stopIds[MAX_STOPS];

                for (int i = 0; i < n; i++)
                {
                    stopIds[i] = getInteger("Enter stop ID to visit: ");
                }

                Path result{};

                if (routing.planRoute(depot, stopIds, n, result))
                {
                    cout << "\n===== PLANNED ROUTE =====\n";
                    cout << "Complete route: ";

                    for (int i = 0; i < result.len; i++)
                    {
                        cout << result.stops[i];

                        if (i < result.len - 1)
                            cout << " -> ";
                    }

                    cout << "\nTotal distance: "
                         << result.distance << " km\n";
                }
                else
                {
                    cout << "\nCould not plan the complete route.\n";
                    cout << "Check stop IDs, road connections, and closed roads.\n";
                }
            }
        }
        else if (choice != 0)
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

int main()
{
    StudentManager students;
    AccountManager accounts;
    RoutingEngine routing;

    if (!students.loadFromFile("students.txt"))
        cout << "No previous student records found. Starting fresh.\n";

    if (!accounts.loadFromFile("accounts.txt"))
        cout << "No previous account records found. Starting fresh.\n";

    if (!routing.loadFromFile("routes.txt"))
        cout << "No previous routing records found. Starting fresh.\n";

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << " SCHOOL BUS ROUTE MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Student Management\n";
        cout << "2. Account Management\n";
        cout << "3. Routing Management\n";
        cout << "0. Exit\n";

        choice = getInteger("Enter choice: ");

        if (choice == 1)
            studentMenu(students);
        else if (choice == 2)
            accountMenu(accounts);
        else if (choice == 3)
            routingMenu(routing);
        else if (choice == 0)
            cout << "Exiting application. Goodbye!\n";
        else
            cout << "Invalid choice. Try again.\n";

    } while (choice != 0);

    return 0;
}
