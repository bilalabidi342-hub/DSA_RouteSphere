#include <cassert>
#include <iostream>
#include <cstring>
#include <cstdio>

#include "../core/trips/trip_manager.h"
#include "../core/routing/CircularList.h"

int main() {
    StudentManager sm;
    assert(sm.addStudent(Student(1, "Alice", "5A", 2)));
    assert(sm.addStudent(Student(2, "Bob", "5B", 3)));
    assert(sm.addStudent(Student(3, "Cara", "6A", 4)));
    Student wrongBus(4, "WrongBus", "6B", 4);
    wrongBus.setBusId(999);
    assert(sm.addStudent(wrongBus));

    CircularList route;
    route.append(1);
    route.append(2);
    route.append(3);
    route.append(4);

    TripManager tm;
    assert(tm.startTrip(101, 201, route, 8, "2026-12-12"));
    assert(tm.isTripActive());
    assert(tm.remainingStopCount() == 4);
    assert(tm.currentStop() == 1);

    assert(tm.advanceStop() == 1);
    assert(tm.currentStop() == 2);

    // Mark pickup, drop, absent and test LinkedStack undo
    assert(!tm.markPickup(sm, 4)); // student 4 is on bus 999, not 101
    assert(tm.markPickup(sm, 1));
    assert(tm.markAbsent(sm, 2));
    assert(tm.markDrop(sm, 3));
    assert(sm.findStudent(1)->getTripMark() == MARK_PICKUP);
    assert(sm.findStudent(2)->getTripMark() == MARK_ABSENT);
    assert(sm.findStudent(3)->getTripMark() == MARK_DROP);
    assert(tm.getPickedUpCount() == 1 && tm.getAbsentCount() == 1 && tm.getDroppedCount() == 1);

    // Undo last mark (Cara's drop)
    assert(tm.undo(sm));
    assert(sm.findStudent(3)->getTripMark() == MARK_NONE);
    assert(tm.getDroppedCount() == 0);

    // Undo Bob's absence and re-mark as pickup
    assert(tm.undo(sm));
    assert(sm.findStudent(2)->getTripMark() == MARK_NONE);
    assert(tm.markPickup(sm, 2));
    assert(tm.getPickedUpCount() == 2 && tm.getAbsentCount() == 0);

    assert(tm.completeTrip());
    assert(!tm.isTripActive());

    // Log another trip with an earlier date, then test Quick Sort & bidirectional browse
    CircularList route2;
    route2.append(1);
    route2.append(5);
    assert(tm.startTrip(102, 202, route2, 15, "2026-12-10"));
    assert(tm.completeTrip());

    TripLog& log = tm.getLog();
    assert(log.size() == 2);

    // Unsorted order: 2026-12-12 then 2026-12-10 -> Quick Sort puts 2026-12-10 first
    log.quickSortByDate();
    log.resetToHead();
    assert(log.current() != nullptr && std::strcmp(log.current()->date, "2026-12-10") == 0);
    assert(log.moveNext());
    assert(std::strcmp(log.current()->date, "2026-12-12") == 0);
    assert(!log.moveNext());
    assert(log.movePrev());
    assert(std::strcmp(log.current()->date, "2026-12-10") == 0);

    // Longest trip report
    TripRecord longest[2];
    assert(log.getLongestTrips(longest, 2) == 2);
    assert(longest[0].distanceKm == 15);
    assert(longest[1].distanceKm == 8);

    // Save & reload data/trips.txt round-trip
    const char* tmpTrips = "/tmp/test_routesphere_trips.txt";
    assert(log.saveToFile(tmpTrips));
    TripLog reloaded;
    assert(reloaded.loadFromFile(tmpTrips));
    assert(reloaded.size() == 2);
    reloaded.resetToTail();
    assert(reloaded.current() != nullptr && std::strcmp(reloaded.current()->date, "2026-12-12") == 0);
    std::remove(tmpTrips);

    std::cout << "trip_test PASSED all assertions!\n";
    return 0;
}
