#include <cassert>
#include <iostream>
#include <cstring>
#include <cstdio>

#include "../core/students/student_manager.h"
#include "../core/fleet/bus_manager.h"
#include "../core/fleet/transport_service.h"
#include "../core/fleet/sorting.h"
#include "../core/fleet/report_manager.h"
#include "../core/routing/RoutingEngine.h"

static void buildSampleMap(RoutingEngine& re) {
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
    RoutingEngine re;
    buildSampleMap(re);

    StudentManager students;
    BusManager buses;
    TransportService svc;

    // One bus of capacity 3
    assert(svc.addBusAndPromote(students, buses, re, Bus(101, "BUS-1", 3, 201)));
    assert(svc.busLoad(buses, 101) == 0);

    // Register 3 students -> all fit on Bus 101
    assert(svc.registerStudent(students, buses, re, 1, "Alice", "5A", 2, 10));
    assert(svc.registerStudent(students, buses, re, 2, "Bob",   "5A", 2, 11));
    assert(svc.registerStudent(students, buses, re, 3, "Cara",  "5B", 3, 12));
    assert(svc.busLoad(buses, 101) == 3);
    assert(svc.waitingCount() == 0);
    assert(svc.studentsAtStop(students, 2) == 2);
    assert(svc.studentsAtStop(students, 3) == 1);

    // Register 2 more students -> FIFO waiting queue [4, 5]
    assert(svc.registerStudent(students, buses, re, 4, "Dan",   "6A", 4, 13));
    assert(svc.registerStudent(students, buses, re, 5, "Eva",   "6A", 5, 14));
    assert(svc.waitingCount() == 2);
    assert(students.findStudent(4)->isWaiting());
    assert(students.findStudent(5)->isWaiting());

    // Remove Bob (2) -> frees seat on Bus 101 -> promotes Dan (4) FIFO, Eva (5) stays waiting
    assert(svc.removeStudent(students, buses, re, 2));
    assert(svc.busLoad(buses, 101) == 3);
    assert(!students.findStudent(4)->isWaiting());
    assert(students.findStudent(4)->getBusId() == 101);
    assert(students.findStudent(5)->isWaiting());
    assert(svc.waitingCount() == 1);

    // Add Bus 102 -> automatically promotes Eva (5)
    assert(svc.addBusAndPromote(students, buses, re, Bus(102, "BUS-2", 3, 202)));
    assert(!students.findStudent(5)->isWaiting());
    assert(students.findStudent(5)->getBusId() == 102);
    assert(svc.busLoad(buses, 102) == 1);
    assert(svc.waitingCount() == 0);

    // Nearest stop lookup from depot (1) falls back to nearest active stop A (2)
    assert(svc.findNearestBusStop(re, 1, 1) == 2);

    // Reject registering a student at an isolated/unreachable stop or blank name
    assert(re.addStop(99, "Isolated", 20, 20));
    assert(!svc.registerStudent(students, buses, re, 99, "IsoKid", "5A", 99, 10));
    assert(!svc.registerStudent(students, buses, re, 98, "   ", "5A", 2, 10));

    // HashMap O(1) lookup & file persistence round-trip
    const char* tmpStudents = "/tmp/test_routesphere_students.txt";
    assert(students.saveToFile(tmpStudents));
    StudentManager loaded;
    assert(loaded.loadFromFile(tmpStudents));
    assert(loaded.getTotalStudents() == 4);
    assert(loaded.findStudent(4) != nullptr);
    assert(std::strcmp(loaded.findStudent(4)->getName(), "Dan") == 0);
    assert(loaded.findStudent(4)->getHomeStopId() == 4);
    std::remove(tmpStudents);

    // Merge sort & Insertion sort & Binary search on students
    {
        Student arr[4];
        for (int i = 0; i < loaded.getTotalStudents(); i++) {
            arr[i] = *loaded.getStudentAt(i);
        }
        FleetSorting::mergeSortStudentsByName(arr, 4);
        assert(std::strcmp(arr[0].getName(), "Alice") == 0);
        assert(std::strcmp(arr[1].getName(), "Cara") == 0);
        assert(std::strcmp(arr[2].getName(), "Dan") == 0);
        assert(std::strcmp(arr[3].getName(), "Eva") == 0);

        assert(FleetSorting::binarySearchStudentByName(arr, 4, "Dan") == 2);
        assert(FleetSorting::binarySearchStudentByName(arr, 4, "Zed") == -1);

        FleetSorting::mergeSortStudentsById(arr, 4);
        assert(FleetSorting::binarySearchStudentById(arr, 4, 5) == 3);

        // Insertion sort on near-sorted array
        Student tmpSwap = arr[0];
        arr[0] = arr[1];
        arr[1] = tmpSwap;
        FleetSorting::insertionSortStudentsByName(arr, 4);
        assert(std::strcmp(arr[0].getName(), "Alice") == 0);
    }

    // Merge-sorted Top-K busiest stops and overloaded buses
    {
        ReportRecord topStops[3];
        int gotStops = ReportManager::topKBusiestStops(re, students, 3, topStops, 3);
        assert(gotStops == 3);
        // Stop 2 (A) has 1 (Alice), Stop 3 (B) has 1 (Cara), Stop 4 (C) has 1 (Dan), Stop 5 (D) has 1 (Eva)
        assert(topStops[0].value == 1);

        ReportRecord topBuses[2];
        int gotBuses = ReportManager::topKOverloadedBuses(buses, 2, topBuses, 2);
        assert(gotBuses == 2);
        // Bus 101 is 3/3 = 100%, Bus 102 is 1/3 = 33%
        assert(topBuses[0].id == 101 && topBuses[0].value == 100);
        assert(topBuses[1].id == 102 && topBuses[1].value == 33);

        Bus busArr[2] = { *buses.getBusAt(1), *buses.getBusAt(0) };
        FleetSorting::mergeSortBusesByLoad(busArr, 2);
        assert(busArr[0].getId() == 101 && busArr[1].getId() == 102);
    }

    std::cout << "student_test PASSED all assertions!\n";
    return 0;
}
