#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "../common.h"
#include <cstring>
#include <cctype>

inline const char* roleToString(Role r) {
    switch (r) {
        case ROLE_PARENT: return "Parent";
        case ROLE_DRIVER: return "Driver";
        case ROLE_ADMIN:  return "Admin";
        default:          return "Unknown";
    }
}

inline bool parseRoleString(const char* str, Role& outRole) {
    if (str == nullptr || str[0] == '\0') {
        return false;
    }
    char lower[16];
    int i = 0;
    while (str[i] != '\0' && i < 15) {
        lower[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(str[i])));
        i++;
    }
    lower[i] = '\0';

    if (std::strcmp(lower, "parent") == 0 || std::strcmp(lower, "0") == 0) {
        outRole = ROLE_PARENT;
        return true;
    }
    if (std::strcmp(lower, "driver") == 0 || std::strcmp(lower, "1") == 0) {
        outRole = ROLE_DRIVER;
        return true;
    }
    if (std::strcmp(lower, "admin") == 0 || std::strcmp(lower, "2") == 0) {
        outRole = ROLE_ADMIN;
        return true;
    }
    return false;
}

class Account {
private:
    int id;
    char name[MAX_NAME];
    char username[MAX_NAME];
    char password[MAX_PASSWORD];
    Role role;

    static void safeCopy(char* dst, int cap, const char* src) {
        if (src == nullptr) {
            dst[0] = '\0';
            return;
        }
        std::strncpy(dst, src, static_cast<size_t>(cap - 1));
        dst[cap - 1] = '\0';
    }

public:
    Account() : id(0), role(ROLE_PARENT) {
        name[0] = '\0';
        username[0] = '\0';
        password[0] = '\0';
    }

    Account(int userId, const char* userName, const char* pass, Role userRole)
        : id(userId), role(userRole) {
        safeCopy(name, MAX_NAME, userName);
        safeCopy(username, MAX_NAME, userName);
        safeCopy(password, MAX_PASSWORD, pass);
    }

    Account(int userId, const char* fullName, const char* userName, const char* pass, Role userRole)
        : id(userId), role(userRole) {
        safeCopy(name, MAX_NAME, fullName);
        safeCopy(username, MAX_NAME, userName);
        safeCopy(password, MAX_PASSWORD, pass);
    }

    int getId() const { return id; }
    const char* getName() const { return name; }
    const char* getUsername() const { return username; }
    const char* getPassword() const { return password; }
    Role getRole() const { return role; }
    const char* getRoleName() const { return roleToString(role); }

    bool checkPassword(const char* candidate) const {
        if (candidate == nullptr) {
            return false;
        }
        return std::strcmp(password, candidate) == 0;
    }
};

#endif
