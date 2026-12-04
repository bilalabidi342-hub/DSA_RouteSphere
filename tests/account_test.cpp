
#include <iostream>
#include "../core/accounts/account_manager.h"
using namespace std;

int main()
{
    AccountManager manager;

    Account a1(1, "admin", "admin123", "Admin");
    Account a2(2, "staff", "staff123", "Staff");
    Account a3(3, "admin", "pass123", "Staff");

    cout << "Adding first account: "
         << manager.addAccount(a1) << endl;

    cout << "Adding second account: "
         << manager.addAccount(a2) << endl;

    cout << "Adding duplicate username: "
         << manager.addAccount(a3) << endl;

    cout << "Total accounts: "
         << manager.getTotalAccounts() << endl;

    Account* found = manager.findAccount(1);

    if (found != nullptr)
        cout << "Found account: " << found->getUsername() << endl;
    else
        cout << "Account not found." << endl;

    cout << "Deleting account 1: "
         << manager.deleteAccount(1) << endl;

    cout << "Total accounts after deletion: "
         << manager.getTotalAccounts() << endl;

    return 0;
}
