
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
using namespace std;

class Account
{
private:
    int id;
    string username;
    string password;
    string role;

public:
    Account(int id, string username, string password, string role)
    {
        this->id = id;
        this->username = username;
        this->password = password;
        this->role = role;
    }

    int getId() const
    {
        return id;
    }

    string getUsername() const
    {
        return username;
    }

    string getPassword() const
    {
        return password;
    }

    string getRole() const
    {
        return role;
    }
};

#endif
