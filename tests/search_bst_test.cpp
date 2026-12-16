#include <cassert>
#include <iostream>
#include <cstring>

#include "../core/search/trie.h"
#include "../core/accounts/user_bst.h"

int main() {
    // 1. Trie prefix search for stops, students, and users
    RoutingEngine re;
    assert(re.addStop(1, "School", 0, 0));
    assert(re.addStop(2, "Alpha Gate", 1, 0));
    assert(re.addStop(3, "Alipur", 2, 0));
    assert(re.addStop(4, "Bazaar", 3, 0));

    StudentManager sm;
    assert(sm.addStudent(Student(101, "Ali Raza", "5A", 2)));
    assert(sm.addStudent(Student(102, "Alina Khan", "5B", 3)));
    assert(sm.addStudent(Student(103, "Bilal", "6A", 4)));

    AccountManager am;
    assert(am.registerUser(50, "Zainab", "zainab", "pw1", ROLE_PARENT));
    assert(am.registerUser(10, "Admin", "admin", "pw2", ROLE_ADMIN));
    assert(am.registerUser(30, "Almas", "almas", "pw3", ROLE_DRIVER));
    assert(am.registerUser(20, "Asad", "asad", "pw4", ROLE_PARENT));

    TrieMatch matches[10];
    assert(PrefixSearchService::searchStops(re, "al", matches, 10) == 2);
    assert(PrefixSearchService::searchStudents(sm, "Al", matches, 10) == 2);
    assert(PrefixSearchService::searchStudents(sm, "Ali", matches, 10) == 2);
    assert(PrefixSearchService::searchStudents(sm, "Alin", matches, 10) == 1);
    assert(PrefixSearchService::searchStudents(sm, "Alin", matches, 10) == 1 && matches[0].id == 102);
    assert(PrefixSearchService::searchStudents(sm, "Zzz", matches, 10) == 0);
    assert(PrefixSearchService::searchUsers(am, "A", matches, 10) == 3);

    // 2. UserBST in-order traversal returns users in strictly sorted ID order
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
