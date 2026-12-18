#include <cassert>
#include <iostream>
#include <cstring>
#include <cstdio>

#include "../core/common.h"
#include "../core/routing/RoutingEngine.h"
#include "../core/accounts/account_manager.h"
#include "../core/accounts/user_bst.h"
#include "../core/students/student_manager.h"
#include "../core/fleet/bus_manager.h"
#include "../core/fleet/transport_service.h"
#include "../core/fleet/sorting.h"
#include "../core/fleet/report_manager.h"
#include "../core/search/trie.h"
#include "../core/trips/trip_manager.h"
#include "../core/storage/storage_manager.h"

int main() {
    // 1. Accounts, login, role permissions, and BST sorted users
    AccountManager accounts;
    assert(accounts.registerUser(3, "Sara Parent", "parent1", "pass1", ROLE_PARENT));
    assert(accounts.registerUser(1, "Transport Admin", "admin", "admin123", ROLE_ADMIN));
    assert(accounts.registerUser(2, "Ali Driver", "driver1", "drv123", ROLE_DRIVER));
    assert(!accounts.registerUser(1, "Dup", "dup", "x", ROLE_PARENT));

    Role loggedRole = ROLE_PARENT;
    int loggedId = -1;
    assert(!accounts.login("admin", "bad", loggedRole, loggedId));
    assert(accounts.login("admin", "admin123", loggedRole, loggedId) && loggedRole == ROLE_ADMIN);
    assert(AccountManager::hasPermission(ROLE_ADMIN, PERM_MANAGE_MAP));
    assert(!AccountManager::hasPermission(ROLE_PARENT, PERM_MANAGE_MAP));
    assert(AccountManager::hasPermission(ROLE_DRIVER, PERM_REPORT_BLOCKED_ROAD));

    UserBST bst;
    bst.buildFromAccountManager(accounts);
    Account sortedUsers[10];
    assert(bst.inOrder(sortedUsers, 10) == 3);
    assert(sortedUsers[0].getId() == 1 && sortedUsers[1].getId() == 2 && sortedUsers[2].getId() == 3);

    // 2. Proposal Section 5 Worked Example Map:
    // S(1)-A(2)=2, S(1)-B(3)=4, A(2)-B(3)=1, A(2)-C(4)=5, B(3)-C(4)=2, B(3)-D(5)=6, C(4)-D(5)=3
    RoutingEngine routing;
    assert(routing.addStop(1, "School", 0, 0));
    assert(routing.addStop(2, "Stop A", 2, 0));
    assert(routing.addStop(3, "Stop B", 3, 1));
    assert(routing.addStop(4, "Stop C", 5, 1));
    assert(routing.addStop(5, "Stop D", 8, 2));
    assert(routing.addRoad(1, 2, 2));
    assert(routing.addRoad(1, 3, 4));
    assert(routing.addRoad(2, 3, 1));
    assert(routing.addRoad(2, 4, 5));
    assert(routing.addRoad(3, 4, 2));
    assert(routing.addRoad(3, 5, 6));
    assert(routing.addRoad(4, 5, 3));

    assert(routing.shortestPath(1, 2).distance == 2);
    assert(routing.shortestPath(1, 3).distance == 3);
    assert(routing.shortestPath(1, 4).distance == 5);
    assert(routing.shortestPath(1, 5).distance == 8);

    // 3. Capacity Dry Run: cap 3, students A=2, B=1, C=2, D=3 (8 total -> needs 3 buses)
    StudentManager students;
    BusManager buses;
    TransportService transport;

    assert(transport.addBusAndPromote(students, buses, routing, Bus(1, "BUS-01", 3, 2)));
    assert(transport.addBusAndPromote(students, buses, routing, Bus(2, "BUS-02", 3, 2)));

    assert(transport.registerStudent(students, buses, routing, 101, "Amina", "5A", 2, 3));
    assert(transport.registerStudent(students, buses, routing, 102, "Bilal", "5A", 2, 3));
    assert(transport.registerStudent(students, buses, routing, 103, "Cheema", "5B", 3, 3));
    assert(transport.registerStudent(students, buses, routing, 104, "Danish", "6A", 4, 3));
    assert(transport.registerStudent(students, buses, routing, 105, "Eman", "6A", 4, 3));
    assert(transport.registerStudent(students, buses, routing, 106, "Farhan", "7A", 5, 3));
    assert(transport.registerStudent(students, buses, routing, 107, "Gohar", "7A", 5, 3));
    assert(transport.registerStudent(students, buses, routing, 108, "Hina", "7B", 5, 3));

    assert(transport.busLoad(buses, 1) == 3);
    assert(transport.busLoad(buses, 2) == 3);
    assert(transport.waitingCount() == 2); // Gohar & Hina in FIFO waitlist

    // Adding Bus 3 promotes Gohar & Hina -> 0 waiting
    assert(transport.addBusAndPromote(students, buses, routing, Bus(3, "BUS-03", 3, 2)));
    assert(transport.waitingCount() == 0);
    assert(transport.busLoad(buses, 3) == 2);

    // 4. Greedy route planning & CircularList & Brute Force comparison
    int stopIds[4] = {5, 4, 3, 2};
    int stopCounts[4] = {
        transport.studentsAtStop(students, 5),
        transport.studentsAtStop(students, 4),
        transport.studentsAtStop(students, 3),
        transport.studentsAtStop(students, 2)
    };
    assert(stopCounts[0] == 3 && stopCounts[1] == 2 && stopCounts[2] == 1 && stopCounts[3] == 2);

    Path routePath{};
    CircularList dailyCycle;
    assert(routing.planRouteForStudents(1, stopIds, stopCounts, 4, routePath, &dailyCycle));
    assert(routePath.distance == 8);
    assert(dailyCycle.size() == 5);

    int gKm = 0, oKm = 0, gap = 0;
    Path gOut{}, oOut{};
    assert(routing.compareGreedyVsBruteForce(1, stopIds, 4, gKm, oKm, gap, gOut, oOut));
    assert(gKm == 8 && oKm == 8 && gap == 0);

    // 5. Road Closure test (B-C = 3-4) via reportBlockedRoad
    RerouteReport rpt{};
    assert(StorageManager::reportBlockedRoad(routing, 3, 4, 1, students, rpt));
    assert(rpt.closed && rpt.rerouted);
    assert(rpt.oldDistanceKm == 8);
    assert(rpt.newDistanceKm == 12);
    assert(rpt.extraDistanceKm == 4);
    assert(rpt.unreachableCount == 0);
    assert(routing.shortestPath(1, 4).distance == 7);
    assert(routing.openRoad(3, 4));

    // 6. Daily Trip, Undo Stack, Doubly Linked Log
    TripManager trips;
    assert(trips.startTrip(1, 2, dailyCycle, routePath.distance, "2026-12-12"));
    assert(trips.markPickup(students, 101));
    assert(trips.markAbsent(students, 102));
    assert(trips.undo(students));
    assert(students.findStudent(102)->getTripMark() == MARK_NONE);
    assert(trips.markPickup(students, 102));
    assert(trips.completeTrip());
    assert(trips.getLog().size() == 1);

    // 7. Trie prefix search, MergeSort, BinarySearch, MaxHeap Top-K
    TrieMatch matches[10];
    assert(PrefixSearchService::searchStudents(students, "Am", matches, 10) == 1);
    assert(PrefixSearchService::searchStops(routing, "Stop", matches, 10) == 4);

    MaxHeap::Record topStops[4];
    assert(ReportManager::topKBusiestStops(routing, students, 4, topStops, 4) == 4);
    assert(topStops[0].id == 5 && topStops[0].value == 3); // Stop D has 3 students

    // 8. saveAll / loadAll persistence round-trip in /tmp
    const std::string tmpDir = "/tmp";
    assert(StorageManager::saveAll(routing, accounts, students, buses, trips.getLog(), tmpDir));

    RoutingEngine r2;
    AccountManager a2;
    StudentManager s2;
    BusManager b2;
    TripLog t2;
    TransportService tr2;
    assert(StorageManager::loadAll(r2, a2, s2, b2, t2, tr2, tmpDir));

    assert(r2.stopCount() == 5 && r2.roadCount() == 7);
    assert(a2.login("admin", "admin123", loggedRole, loggedId) && loggedRole == ROLE_ADMIN);
    assert(s2.getTotalStudents() == 8);
    assert(b2.getTotalBuses() == 3);
    assert(t2.size() == 1);

    std::remove("/tmp/map.txt");
    std::remove("/tmp/users.txt");
    std::remove("/tmp/students.txt");
    std::remove("/tmp/buses.txt");
    std::remove("/tmp/trips.txt");

    std::cout << "e2e_dryrun_test PASSED all assertions!\n";
    return 0;
}
