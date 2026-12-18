#include <cassert>
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>

#include "../core/common.h"
#include "../core/accounts/account_manager.h"
#include "../core/accounts/user_bst.h"
#include "../core/routing/RoutingEngine.h"
#include "../core/students/student_manager.h"
#include "../core/fleet/bus_manager.h"
#include "../core/fleet/transport_service.h"
#include "../core/fleet/sorting.h"
#include "../core/fleet/report_manager.h"
#include "../core/trips/trip_manager.h"
#include "../core/storage/storage_manager.h"

static void buildTestMap(RoutingEngine& re) {
    assert(re.addStop(1, "S", 0, 0));
    assert(re.addStop(2, "A", 2, 0));
    assert(re.addStop(3, "B", 3, 1));
    assert(re.addStop(4, "C", 5, 1));
    assert(re.addStop(5, "D", 8, 2));
    assert(re.addRoad(1, 2, 2));
    assert(re.addRoad(1, 3, 4));
    assert(re.addRoad(2, 3, 1));
    assert(re.addRoad(2, 4, 5));
    assert(re.addRoad(3, 4, 2));
    assert(re.addRoad(3, 5, 6));
    assert(re.addRoad(4, 5, 3));
}

int main() {
    // 1. Registration & Login + Hash Collisions + RBAC
    {
        AccountManager am;
        assert(am.registerUser(1, "Admin", "admin", "apw", ROLE_ADMIN));
        assert(am.registerUser(2, "Driver", "drv", "dpw", ROLE_DRIVER));
        assert(am.registerUser(3, "Parent", "par", "ppw", ROLE_PARENT));

        Role r = ROLE_PARENT;
        int uid = -1;
        assert(am.login("admin", "apw", r, uid) && r == ROLE_ADMIN);
        assert(am.login("drv", "dpw", r, uid) && r == ROLE_DRIVER);
        assert(am.login("par", "ppw", r, uid) && r == ROLE_PARENT);
        assert(!am.login("admin", "wrong", r, uid));
        assert(!am.loginById(999, "apw", r));
        assert(!am.registerUser(4, "", "u4", "pw", ROLE_PARENT));
        assert(!am.registerUser(4, "N", "", "pw", ROLE_PARENT));
        assert(!am.registerUser(4, "N", "u4", "", ROLE_PARENT));
        assert(!am.registerUser(1, "Dup", "dup", "pw", ROLE_ADMIN));

        // 20 colliding IDs (all id % 127 == 10)
        for (int k = 1; k <= 20; k++) {
            int cid = 10 + k * 127;
            char uname[16];
            std::snprintf(uname, sizeof(uname), "col%d", k);
            assert(am.registerUser(cid, uname, uname, "pw", ROLE_PARENT));
        }
        for (int k = 1; k <= 20; k++) {
            int cid = 10 + k * 127;
            assert(am.findAccount(cid) != nullptr);
            assert(am.deleteAccount(cid));
            assert(am.findAccount(cid) == nullptr);
        }

        assert(!AccountManager::hasPermission(ROLE_PARENT, PERM_MANAGE_MAP));
        assert(!AccountManager::hasPermission(ROLE_PARENT, PERM_MANAGE_FLEET_PLAN));
        assert(!AccountManager::hasPermission(ROLE_PARENT, PERM_SAVE_LOAD));
        assert(!AccountManager::hasPermission(ROLE_DRIVER, PERM_MANAGE_USERS));
        assert(!AccountManager::hasPermission(ROLE_DRIVER, PERM_SAVE_LOAD));
        assert(AccountManager::hasPermission(ROLE_ADMIN, PERM_SAVE_LOAD));
    }

    // 2 & 3. Map (Adjacency List) & Array-based Dijkstra edge cases
    {
        RoutingEngine single;
        assert(single.addStop(1, "Only", 0, 0));
        assert(!single.addStop(1, "Dup", 0, 0));
        assert(!single.addRoad(1, 99, 5));
        assert(!single.addRoad(1, 1, 5));
        Path selfPath = single.shortestPath(1, 1);
        assert(selfPath.found && selfPath.len == 1 && selfPath.distance == 0);

        assert(single.addStop(2, "Iso", 5, 5));
        assert(!single.addRoad(1, 2, 0));
        assert(!single.addRoad(1, 2, -3));
        Path unreach = single.shortestPath(1, 2);
        assert(!unreach.found && unreach.len == 0 && unreach.distance == 0);

        RoutingEngine re;
        buildTestMap(re);
        Path pD = re.shortestPath(1, 5);
        assert(pD.found && pD.distance == 8 && pD.len == 5);
        assert(pD.stops[0] == 1 && pD.stops[1] == 2 && pD.stops[2] == 3 &&
               pD.stops[3] == 4 && pD.stops[4] == 5);
    }

    // 4, 5, 6. Student Assignment, Greedy Route, CircularList, Road Closure
    {
        RoutingEngine re;
        buildTestMap(re);
        StudentManager sm;
        BusManager bm;
        TransportService svc;

        // Empty queue promotion does nothing
        assert(svc.promoteWaiting(sm, bm, re) == 0);
        assert(!svc.removeStudent(sm, bm, re, 999));

        assert(svc.addBusAndPromote(sm, bm, re, Bus(1, "B1", 3, 10)));
        assert(svc.addBusAndPromote(sm, bm, re, Bus(2, "B2", 3, 10)));
        assert(bm.findBus(1)->freeSeats() == 3);

        // 8 students (A=2, B=1, C=2, D=3) -> 6 assigned, 2 waitlisted in FIFO order (7, 8)
        assert(svc.registerStudent(sm, bm, re, 1, "S1", "5A", 2));
        assert(svc.registerStudent(sm, bm, re, 2, "S2", "5A", 2));
        assert(svc.registerStudent(sm, bm, re, 3, "S3", "5B", 3));
        assert(svc.registerStudent(sm, bm, re, 4, "S4", "6A", 4));
        assert(svc.registerStudent(sm, bm, re, 5, "S5", "6A", 4));
        assert(svc.registerStudent(sm, bm, re, 6, "S6", "7A", 5));
        assert(bm.findBus(1)->freeSeats() == 0);
        assert(bm.findBus(2)->freeSeats() == 0);

        assert(svc.registerStudent(sm, bm, re, 7, "S7", "7A", 5));
        assert(svc.registerStudent(sm, bm, re, 8, "S8", "7B", 5));
        assert(!svc.registerStudent(sm, bm, re, 1, "Dup", "5A", 2)); // duplicate student ID
        assert(svc.waitingCount() == 2);

        // Remove S2 -> promotes S7 (FIFO), S8 still waiting
        assert(svc.removeStudent(sm, bm, re, 2));
        assert(!sm.findStudent(7)->isWaiting() && sm.findStudent(8)->isWaiting());
        // Add Bus 3 -> promotes S8
        assert(svc.addBusAndPromote(sm, bm, re, Bus(3, "B3", 3, 10)));
        assert(!sm.findStudent(8)->isWaiting() && svc.waitingCount() == 0);

        // CircularList edge cases: empty & 1-stop
        CircularList emptyCl;
        assert(emptyCl.isEmpty() && emptyCl.head() == nullptr);
        CircularList oneCl;
        oneCl.append(1);
        assert(oneCl.size() == 1 && oneCl.head()->next == oneCl.head());

        // Close already closed road and non-existent road
        assert(!re.closeRoad(1, 5));
        assert(re.closeRoad(3, 4));
        assert(re.closeRoad(3, 4)); // idempotent
        assert(re.openRoad(3, 4));
    }

    // 7. Daily Trip: ArrayQueue full/empty, multi-undo, empty/1-entry TripLog
    {
        ArrayQueue aq;
        for (int i = 0; i < 64; i++) assert(aq.enqueue(i));
        assert(aq.isFull() && !aq.enqueue(64));
        for (int i = 0; i < 64; i++) assert(aq.dequeue() == i);
        assert(aq.isEmpty() && aq.dequeue() == -1);

        StudentManager sm;
        assert(sm.addStudent(Student(1, "A", "5A", 2)));
        assert(sm.addStudent(Student(2, "B", "5A", 3)));
        assert(sm.addStudent(Student(3, "C", "5A", 4)));

        CircularList cl;
        cl.append(1); cl.append(2);
        TripManager tm;
        assert(tm.getLog().isEmpty() && tm.getLog().current() == nullptr);
        assert(!tm.getLog().moveNext() && !tm.getLog().movePrev());

        assert(tm.startTrip(1, 2, cl, 8, "2026-12-12"));
        assert(!tm.undo(sm)); // undo on empty stack
        assert(tm.markPickup(sm, 1));
        assert(tm.markDrop(sm, 2));
        assert(tm.markAbsent(sm, 3));
        assert(tm.undo(sm) && sm.findStudent(3)->getTripMark() == MARK_NONE);
        assert(tm.undo(sm) && sm.findStudent(2)->getTripMark() == MARK_NONE);
        assert(tm.undo(sm) && sm.findStudent(1)->getTripMark() == MARK_NONE);
        assert(!tm.undo(sm));
        assert(tm.completeTrip());

        // 1-entry log
        assert(tm.getLog().size() == 1);
        tm.getLog().resetToHead();
        assert(tm.getLog().current() != nullptr);
        assert(!tm.getLog().moveNext() && !tm.getLog().movePrev());
    }

    // 8. Search, Sorting, Reports, UserBST, QuickSort, InsertionSort
    {
        // Merge sort edge cases: empty, 1, already sorted, reverse, duplicates + stability
        Student emptyS[1];
        FleetSorting::mergeSortStudentsByName(emptyS, 0);

        Student oneS[1] = { Student(1, "Solo", "5A", 2) };
        FleetSorting::mergeSortStudentsByName(oneS, 1);
        assert(FleetSorting::binarySearchStudentByName(oneS, 1, "Solo") == 0);
        assert(FleetSorting::binarySearchStudentByName(oneS, 1, "Missing") == -1);

        Student dupS[4] = {
            Student(30, "Same", "5A", 2),
            Student(10, "Alpha", "5A", 2),
            Student(20, "Same", "5B", 3),
            Student(40, "Zeta", "6A", 4)
        };
        FleetSorting::mergeSortStudentsByName(dupS, 4);
        assert(std::strcmp(dupS[0].getName(), "Alpha") == 0);
        assert(dupS[1].getId() == 20 && dupS[2].getId() == 30);
        assert(FleetSorting::binarySearchStudentByName(dupS, 4, "Alpha") == 0); // first element
        assert(FleetSorting::binarySearchStudentByName(dupS, 4, "Zeta") == 3);  // last element

        // Top-K edge cases: K=0, K=1, K > size
        RoutingEngine re;
        buildTestMap(re);
        StudentManager sm;
        sm.addStudent(Student(1, "A", "5A", 2));
        ReportRecord out[10];
        assert(ReportManager::topKBusiestStops(re, sm, 0, out, 10) == 0);
        assert(ReportManager::topKBusiestStops(re, sm, 1, out, 10) == 1 && out[0].id == 2);
        assert(ReportManager::topKBusiestStops(re, sm, 20, out, 10) == 5);

        // UserBST: empty, duplicate rejection (must NOT overwrite original), sorted-input degenerate tree
        UserBST bst;
        Account bstOut[10];
        assert(bst.inOrder(bstOut, 10) == 0);
        for (int i = 1; i <= 5; i++) {
            assert(bst.insert(Account(i, "Original", "u", "pw", ROLE_PARENT)));
        }
        assert(!bst.insert(Account(3, "Overwritten", "u3", "pw", ROLE_ADMIN)));
        assert(std::strcmp(bst.find(3)->getName(), "Original") == 0);
        assert(bst.inOrder(bstOut, 10) == 5);
        for (int i = 0; i < 5; i++) assert(bstOut[i].getId() == i + 1);

        // TripLog QuickSort: duplicates & already sorted
        TripLog tl;
        TripRecord r1{1, 1, 2, "2026-12-10", 5, 1, 0, 0, 8};
        TripRecord r2{2, 1, 2, "2026-12-10", 5, 2, 0, 0, 8};
        TripRecord r3{3, 1, 2, "2026-12-11", 5, 3, 0, 0, 8};
        tl.append(r3); tl.append(r2); tl.append(r1);
        tl.quickSortByDate();
        tl.quickSortByDate(); // already sorted
        tl.resetToHead();
        assert(tl.current()->tripId == 1);
        assert(tl.moveNext() && tl.current()->tripId == 2);
        assert(tl.moveNext() && tl.current()->tripId == 3);
    }

    // 10. File Save/Load edge cases: missing, empty, partial, corrupted trailing tokens
    {
        const char* missing = "/tmp/does_not_exist_routesphere.txt";
        const char* emptyF  = "/tmp/qa_empty.txt";
        const char* corrupt = "/tmp/qa_corrupt.txt";

        { std::ofstream f(emptyF); }
        { std::ofstream f(corrupt); f << "1\n1 \"Admin\" \"admin\" \"pw\" \"Admin\"\ngarbage\n"; }

        AccountManager am;
        RoutingEngine re;
        StudentManager sm;
        BusManager bm;
        TripLog tl;

        assert(!am.loadFromFile(missing) && !am.loadFromFile(emptyF) && !am.loadFromFile(corrupt));
        assert(!re.loadFromFile(missing) && !re.loadFromFile(emptyF) && !re.loadFromFile(corrupt));
        assert(!sm.loadFromFile(missing) && !sm.loadFromFile(emptyF) && !sm.loadFromFile(corrupt));
        assert(!bm.loadFromFile(missing) && !bm.loadFromFile(emptyF) && !bm.loadFromFile(corrupt));
        assert(!tl.loadFromFile(missing) && !tl.loadFromFile(emptyF) && !tl.loadFromFile(corrupt));

        std::remove(emptyF);
        std::remove(corrupt);
    }

    std::cout << "qa_full_test PASSED all assertions!\n";
    return 0;
}
