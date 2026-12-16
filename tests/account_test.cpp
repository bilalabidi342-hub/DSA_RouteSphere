#include <cassert>
#include <iostream>
#include <cstring>
#include <cstdio>

#include "../core/accounts/account_manager.h"

int main() {
    AccountManager mgr;

    // Register Admin, Driver, Parent
    assert(mgr.registerUser(1, "System Admin", "admin", "admin123", ROLE_ADMIN));
    assert(mgr.registerUser(2, "Ali Driver", "driver1", "drvpass", ROLE_DRIVER));
    assert(mgr.registerUser(3, "Sara Parent", "parent1", "parpass", ROLE_PARENT));

    // Reject duplicate ID, duplicate username, and blank fields via HashMap
    assert(!mgr.registerUser(1, "Other", "other", "pass", ROLE_PARENT));
    assert(!mgr.registerUser(4, "Dup User", "admin", "pass", ROLE_PARENT));
    assert(!mgr.registerUser(5, "   ", "blank1", "pass", ROLE_PARENT));
    assert(!mgr.registerUser(6, "Valid", "   ", "pass", ROLE_PARENT));
    assert(!mgr.registerUser(7, "Valid", "u7", "   ", ROLE_PARENT));
    assert(mgr.getTotalAccounts() == 3);

    // Login checks password and returns role
    Role role = ROLE_PARENT;
    int uid = -1;
    assert(mgr.login("admin", "admin123", role, uid) && role == ROLE_ADMIN && uid == 1);
    assert(mgr.login("driver1", "drvpass", role, uid) && role == ROLE_DRIVER && uid == 2);
    assert(mgr.login("parent1", "parpass", role, uid) && role == ROLE_PARENT && uid == 3);
    assert(mgr.loginById(3, "parpass", role) && role == ROLE_PARENT);
    assert(!mgr.login("admin", "wrongpass", role, uid));
    assert(!mgr.login("missing", "admin123", role, uid));

    // Proposal Section 3 Role Privileges
    assert(AccountManager::hasPermission(ROLE_ADMIN, PERM_MANAGE_MAP));
    assert(AccountManager::hasPermission(ROLE_ADMIN, PERM_SAVE_LOAD));
    assert(!AccountManager::hasPermission(ROLE_PARENT, PERM_MANAGE_MAP));
    assert(!AccountManager::hasPermission(ROLE_PARENT, PERM_MARK_TRIP));
    assert(AccountManager::hasPermission(ROLE_PARENT, PERM_REGISTER_CHILD));
    assert(AccountManager::hasPermission(ROLE_PARENT, PERM_REQUEST_STOP_CHANGE));
    assert(!AccountManager::hasPermission(ROLE_DRIVER, PERM_REGISTER_CHILD));
    assert(AccountManager::hasPermission(ROLE_DRIVER, PERM_MARK_TRIP));
    assert(AccountManager::hasPermission(ROLE_DRIVER, PERM_REPORT_BLOCKED_ROAD));
    assert(!AccountManager::hasPermission(ROLE_DRIVER, PERM_MANAGE_USERS));

    // Save and reload preserving password & role
    const char* tmpUsers = "/tmp/test_routesphere_users.txt";
    assert(mgr.saveToFile(tmpUsers));

    AccountManager loaded;
    assert(loaded.loadFromFile(tmpUsers));
    assert(loaded.getTotalAccounts() == 3);
    assert(loaded.login("parent1", "parpass", role, uid) && role == ROLE_PARENT && uid == 3);
    assert(!loaded.login("parent1", "wrong", role, uid));
    std::remove(tmpUsers);

    // Delete account updates hash maps
    assert(loaded.deleteAccount(2));
    assert(loaded.getTotalAccounts() == 2);
    assert(loaded.findAccount(2) == nullptr);
    assert(!loaded.login("driver1", "drvpass", role, uid));
    assert(loaded.findAccount(3) != nullptr);

    std::cout << "account_test PASSED all assertions!\n";
    return 0;
}
