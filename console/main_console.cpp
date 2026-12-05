
#include <iostream>
#include <limits>
#include <string>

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
                cout << "Student added successfully.\n";
            else
                cout << "Student ID already exists.\n";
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
                cout << "Student not found.\n";
        }
        else if (choice == 4)
        {
            int id = getInteger("Enter student ID: ");

            if (manager.deleteStudent(id))
                cout << "Student deleted successfully.\n";
            else
                cout << "Student not found.\n";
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
                cout << "Account added successfully.\n";
            else
                cout << "Account ID or username already exists.\n";
        }
        else if (choice == 2)
        {
            const vector<Account>& accounts = manager.getAccounts();

            if (accounts.empty())
                cout << "No accounts found.\n";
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
                cout << "Account not found.\n";
        }
        else if (choice == 4)
        {
            int id = getInteger("Enter account ID: ");

            if (manager.deleteAccount(id))
                cout << "Account deleted successfully.\n";
            else
                cout << "Account not found.\n";
        }
        else if (choice != 0)
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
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
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");

        if (choice == 1)
        {
            int id = getInteger("Enter stop ID: ");
            string name = getText("Enter stop name: ");
            int x = getInteger("Enter X coordinate: ");
            int y = getInteger("Enter Y coordinate: ");

            if (routing.addStop(id, name.c_str(), x, y))
                cout << "Stop added successfully.\n";
            else
                cout << "Could not add stop. Check ID or name.\n";
        }
        else if (choice == 2)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");
            int km = getInteger("Enter distance in km: ");

            if (routing.addRoad(a, b, km))
                cout << "Road added successfully.\n";
            else
                cout << "Could not add road. Check stop IDs or distance.\n";
        }
        else if (choice == 3)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");

            if (routing.closeRoad(a, b))
                cout << "Road closed successfully.\n";
            else
                cout << "Road not found or could not be closed.\n";
        }
        else if (choice == 4)
        {
            int a = getInteger("Enter first stop ID: ");
            int b = getInteger("Enter second stop ID: ");

            if (routing.openRoad(a, b))
                cout << "Road reopened successfully.\n";
            else
                cout << "Road not found or could not be reopened.\n";
        }
        else if (choice == 5)
        {
            cout << "Total stops: " << routing.stopCount() << "\n";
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
