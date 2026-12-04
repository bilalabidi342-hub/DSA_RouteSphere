
#ifndef ACCOUNT_MANAGER_H
#define ACCOUNT_MANAGER_H

#include "account.h"
#include <vector>
using namespace std;

class AccountManager
{
private:
    vector<Account> accounts;

public:

    bool addAccount(Account account)
    {
        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].getId() == account.getId() ||
                accounts[i].getUsername() == account.getUsername())
            {
                return false;
            }
        }

        accounts.push_back(account);
        return true;
    }

    Account* findAccount(int id)
    {
        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].getId() == id)
                return &accounts[i];
        }

        return nullptr;
    }

    bool deleteAccount(int id)
    {
        for (int i = 0; i < accounts.size(); i++)
        {
            if (accounts[i].getId() == id)
            {
                accounts.erase(accounts.begin() + i);
                return true;
            }
        }

        return false;
    }

    int getTotalAccounts()
    {
        return accounts.size();
    }

    const vector<Account>& getAccounts() const
    {
        return accounts;
    }
};

#endif
