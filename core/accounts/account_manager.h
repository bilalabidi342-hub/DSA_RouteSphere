#ifndef ACCOUNT_MANAGER_H
#define ACCOUNT_MANAGER_H

#include "account.h"
#include "hash_map.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <string>

enum Permission {
    PERM_VIEW_ASSIGNED = 0,
    PERM_REGISTER_CHILD,
    PERM_REQUEST_STOP_CHANGE,
    PERM_SEARCH_PREFIX,
    PERM_VIEW_ROUTE,
    PERM_MARK_TRIP,
    PERM_REPORT_BLOCKED_ROAD,
    PERM_MANAGE_MAP,
    PERM_MANAGE_FLEET_PLAN,
    PERM_MANAGE_USERS,
    PERM_VIEW_REPORTS,
    PERM_VIEW_LIMITED_REPORTS,
    PERM_SAVE_LOAD
};

class AccountManager {
private:
    Account accounts[MAX_USERS];
    int totalAccounts;
    IntHashMap idMap;
    StringHashMap usernameMap;

    void rebuildMaps() {
        idMap.clear();
        usernameMap.clear();
        for (int i = 0; i < totalAccounts; i++) {
            idMap.insertOrUpdate(accounts[i].getId(), i);
            usernameMap.insertOrUpdate(accounts[i].getUsername(), i);
        }
    }

public:
    AccountManager() : totalAccounts(0) {}

    static bool isBlank(const char* s) {
        if (s == nullptr || s[0] == '\0') return true;
        for (int i = 0; s[i] != '\0'; i++) {
            if (!std::isspace(static_cast<unsigned char>(s[i]))) return false;
        }
        return true;
    }

    bool registerUser(
        int id,
        const char* name,
        const char* username,
        const char* password,
        Role role
    ) {
        if (id <= 0 || isBlank(name) || isBlank(username) || isBlank(password)) {
            return false;
        }
        if (std::strlen(name) >= MAX_NAME ||
            std::strlen(username) >= MAX_NAME ||
            std::strlen(password) >= MAX_PASSWORD) {
            return false;
        }
        if (totalAccounts >= MAX_USERS) {
            return false;
        }
        if (idMap.contains(id) || usernameMap.contains(username)) {
            return false;
        }

        int idx = totalAccounts++;
        accounts[idx] = Account(id, name, username, password, role);
        idMap.insertOrUpdate(id, idx);
        usernameMap.insertOrUpdate(username, idx);
        return true;
    }

    bool addAccount(const Account& account) {
        return registerUser(
            account.getId(),
            account.getName(),
            account.getUsername(),
            account.getPassword(),
            account.getRole()
        );
    }

    Account* findAccount(int id) {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return nullptr;
        }
        return &accounts[idx];
    }

    const Account* findAccount(int id) const {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return nullptr;
        }
        return &accounts[idx];
    }

    Account* findByUsername(const char* username) {
        int idx = -1;
        if (!usernameMap.get(username, idx)) {
            return nullptr;
        }
        return &accounts[idx];
    }

    bool login(const char* username, const char* password, Role& outRole, int& outId) const {
        int idx = -1;
        if (!usernameMap.get(username, idx)) {
            return false;
        }
        if (!accounts[idx].checkPassword(password)) {
            return false;
        }
        outRole = accounts[idx].getRole();
        outId = accounts[idx].getId();
        return true;
    }

    bool loginById(int id, const char* password, Role& outRole) const {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return false;
        }
        if (!accounts[idx].checkPassword(password)) {
            return false;
        }
        outRole = accounts[idx].getRole();
        return true;
    }

    static bool hasPermission(Role role, Permission perm) {
        if (role == ROLE_ADMIN) {
            return true;
        }
        if (role == ROLE_PARENT) {
            switch (perm) {
                case PERM_VIEW_ASSIGNED:
                case PERM_REGISTER_CHILD:
                case PERM_REQUEST_STOP_CHANGE:
                case PERM_SEARCH_PREFIX:
                case PERM_VIEW_ROUTE:
                    return true;
                default:
                    return false;
            }
        }
        if (role == ROLE_DRIVER) {
            switch (perm) {
                case PERM_VIEW_ASSIGNED:
                case PERM_SEARCH_PREFIX:
                case PERM_VIEW_ROUTE:
                case PERM_MARK_TRIP:
                case PERM_REPORT_BLOCKED_ROAD:
                case PERM_VIEW_LIMITED_REPORTS:
                    return true;
                default:
                    return false;
            }
        }
        return false;
    }

    bool deleteAccount(int id) {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return false;
        }

        // Swap with last element for O(1) removal and update maps
        int last = totalAccounts - 1;
        if (idx != last) {
            accounts[idx] = accounts[last];
        }
        totalAccounts--;
        rebuildMaps();
        return true;
    }

    int getTotalAccounts() const {
        return totalAccounts;
    }

    const Account* getAccountAt(int index) const {
        if (index < 0 || index >= totalAccounts) {
            return nullptr;
        }
        return &accounts[index];
    }

    void clear() {
        totalAccounts = 0;
        idMap.clear();
        usernameMap.clear();
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << totalAccounts << '\n';
        for (int i = 0; i < totalAccounts; i++) {
            file << accounts[i].getId() << ' '
                 << std::quoted(accounts[i].getName()) << ' '
                 << std::quoted(accounts[i].getUsername()) << ' '
                 << std::quoted(accounts[i].getPassword()) << ' '
                 << std::quoted(accounts[i].getRoleName()) << '\n';
        }

        return file.good();
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        int count = 0;
        if (!(file >> count) || count < 0 || count > MAX_USERS) {
            return false;
        }

        Account tempAccounts[MAX_USERS];
        IntHashMap tempIds;
        StringHashMap tempUsernames;

        for (int i = 0; i < count; i++) {
            int id = 0;
            std::string name, username, password, roleStr;
            if (!(file >> id >> std::quoted(name) >> std::quoted(username)
                       >> std::quoted(password) >> std::quoted(roleStr))) {
                return false;
            }
            Role r = ROLE_PARENT;
            if (!parseRoleString(roleStr.c_str(), r)) {
                return false;
            }
            if (id <= 0 || name.empty() || name.length() >= MAX_NAME ||
                username.empty() || username.length() >= MAX_NAME ||
                password.empty() || password.length() >= MAX_PASSWORD) {
                return false;
            }
            if (tempIds.contains(id) || tempUsernames.contains(username.c_str())) {
                return false;
            }
            tempAccounts[i] = Account(id, name.c_str(), username.c_str(), password.c_str(), r);
            tempIds.insertOrUpdate(id, i);
            tempUsernames.insertOrUpdate(username.c_str(), i);
        }

        std::string extraToken;
        if (file >> extraToken) {
            return false;
        }

        clear();
        for (int i = 0; i < count; i++) {
            addAccount(tempAccounts[i]);
        }
        return true;
    }
};

#endif
