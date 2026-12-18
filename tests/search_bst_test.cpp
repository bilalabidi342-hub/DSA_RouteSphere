#include <cassert>
#include <iostream>
#include <cstring>

#include "../core/accounts/user_bst.h"

int main() {
    AccountManager am;
    assert(am.registerUser(50, "Zainab", "zainab", "pw1", ROLE_PARENT));
    assert(am.registerUser(10, "Admin", "admin", "pw2", ROLE_ADMIN));
    assert(am.registerUser(30, "Almas", "almas", "pw3", ROLE_DRIVER));
    assert(am.registerUser(20, "Asad", "asad", "pw4", ROLE_PARENT));

    // UserBST in-order traversal returns users in strictly sorted ID order
    UserBST bst;
    bst.buildFromAccountManager(am);
    assert(bst.size() == 4);
    assert(bst.find(30) != nullptr && std::strcmp(bst.find(30)->getName(), "Almas") == 0);

    Account sorted[10];
    int n = bst.inOrder(sorted, 10);
    assert(n == 4);
    assert(sorted[0].getId() == 10);
    assert(sorted[1].getId() == 20);
    assert(sorted[2].getId() == 30);
    assert(sorted[3].getId() == 50);

    std::cout << "search_bst_test PASSED all assertions!\n";
    return 0;
}
