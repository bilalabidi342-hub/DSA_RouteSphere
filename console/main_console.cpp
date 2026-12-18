#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <cstdlib>
#include <cerrno>

#include "../core/common.h"
#include "../core/students/student_manager.h"
#include "../core/accounts/account_manager.h"
#include "../core/accounts/user_bst.h"
#include "../core/routing/RoutingEngine.h"
#include "../core/fleet/bus_manager.h"
#include "../core/fleet/transport_service.h"
#include "../core/fleet/sorting.h"
#include "../core/fleet/report_manager.h"
#include "../core/search/trie.h"
#include "../core/trips/trip_manager.h"
#include "../core/storage/storage_manager.h"

using namespace std;

int getInteger(const string& message) {
    string line;
    while (true) {
        cout << message;
        if (!getline(cin, line)) {
            return 0;
        }
        if (line.empty()) {
            cout << "Invalid input. Enter a number.\n";
            continue;
        }
        char* endPtr = nullptr;
        errno = 0;
        long val = std::strtol(line.c_str(), &endPtr, 10);
        while (endPtr != nullptr && (*endPtr == ' ' || *endPtr == '\t' || *endPtr == '\r')) {
            endPtr++;
        }
        if (errno == 0 && endPtr != line.c_str() && *endPtr == '\0' &&
            val >= std::numeric_limits<int>::min() &&
            val <= std::numeric_limits<int>::max()) {
            return static_cast<int>(val);
        }
        cout << "Invalid input. Enter a number.\n";
    }
}

string getText(const string& message) {
    string value;
    cout << message;
    if (!getline(cin, value)) {
        return "";
    }
    return value;
}

bool requirePermission(Role role, Permission perm) {
    if (!AccountManager::hasPermission(role, perm)) {
        cout << "Access denied for role '" << roleToString(role) << "'.\n";
        return false;
    }
    return true;
}

void printPath(const Path& p) {
    for (int i = 0; i < p.len; i++) {
        cout << p.stops[i];
        if (i < p.len - 1) cout << " -> ";
    }
    cout << "\nTotal distance: " << p.distance << " km"
         << " | Est. time: " << RoutingEngine::estimateMinutes(p.distance)
         << " min (" << fixed << setprecision(2) << RoutingEngine::estimateHours(p.distance) << " h)\n";
}

void studentMenu(
    Role currentRole,
    int currentUserId,
    StudentManager& students,
    BusManager& buses,
    RoutingEngine& routing,
    TransportService& transport
) {
    int choice;
    do {
        cout << "\n===== STUDENT MANAGEMENT =====\n";
        cout << "1. Register Child / Student\n";
        cout << "2. View Students (Merge Sorted by Name)\n";
        cout << "3. Lookup Student by ID (Hash Map)\n";
        cout << "4. Search Student by Name (Binary Search)\n";
        cout << "5. Request Stop Change\n";
        cout << "6. View Waiting Queue\n";
        cout << "7. Remove Student (Promotes Waitlist)\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");

        if (choice == 1) {
            if (!requirePermission(currentRole, PERM_REGISTER_CHILD)) continue;
            int id = getInteger("Enter student ID: ");
            string name = getText("Enter student name: ");
            string className = getText("Enter class: ");
            int homeStop = getInteger("Enter home stop ID: ");
            int parentId = (currentRole == ROLE_PARENT) ? currentUserId : getInteger("Enter parent user ID (-1 if none): ");

            if (transport.registerStudent(students, buses, routing, id, name.c_str(), className.c_str(), homeStop, parentId)) {
                const Student* s = students.findStudent(id);
                cout << "Student registered! Assigned stop: " << s->getAssignedStopId();
                if (s->isWaiting()) {
                    cout << " | All buses full -> placed in FIFO waiting queue.\n";
                } else {
                    cout << " | Assigned Bus ID: " << s->getBusId() << "\n";
                }
            } else {
                cout << "Registration failed (duplicate ID, invalid fields, or unknown stop).\n";
            }
        } else if (choice == 2) {
            if (!requirePermission(currentRole, PERM_VIEW_ASSIGNED)) continue;
            int n = students.getTotalStudents();
            if (n == 0) {
                cout << "No students found.\n";
                continue;
            }
            Student arr[MAX_STUDENTS];
            int visible = 0;
            for (int i = 0; i < n; i++) {
                const Student* s = students.getStudentAt(i);
                if (currentRole != ROLE_PARENT || s->getParentId() == currentUserId) {
                    arr[visible++] = *s;
                }
            }
            if (visible == 0) {
                cout << "No matching student records.\n";
                continue;
            }
            FleetSorting::mergeSortStudentsByName(arr, visible);
            for (int i = 0; i < visible; i++) {
                cout << "ID: " << arr[i].getId()
                     << " | Name: " << arr[i].getName()
                     << " | Class: " << arr[i].getClassName()
                     << " | Stop: " << arr[i].getAssignedStopId()
                     << " | Bus: " << (arr[i].isWaiting() ? "WAITLIST" : to_string(arr[i].getBusId()))
                     << "\n";
            }
        } else if (choice == 3) {
            if (!requirePermission(currentRole, PERM_VIEW_ASSIGNED)) continue;
            int id = getInteger("Enter student ID: ");
            const Student* s = students.findStudent(id);
            if (s != nullptr) {
                if (currentRole == ROLE_PARENT && s->getParentId() != currentUserId) {
                    cout << "Access denied: Parents can only view their own registered children.\n";
                    continue;
                }
                cout << "ID: " << s->getId() << " | Name: " << s->getName()
                     << " | Class: " << s->getClassName()
                     << " | Home Stop: " << s->getHomeStopId()
                     << " | Assigned Stop: " << s->getAssignedStopId()
                     << " | Bus: " << (s->isWaiting() ? "WAITLIST" : to_string(s->getBusId())) << "\n";
            } else {
                cout << "Student not found.\n";
            }
        } else if (choice == 4) {
            if (!requirePermission(currentRole, PERM_VIEW_ASSIGNED)) continue;
            string target = getText("Enter exact student name: ");
            int n = students.getTotalStudents();
            Student arr[MAX_STUDENTS];
            int visible = 0;
            for (int i = 0; i < n; i++) {
                const Student* s = students.getStudentAt(i);
                if (currentRole != ROLE_PARENT || s->getParentId() == currentUserId) {
                    arr[visible++] = *s;
                }
            }
            FleetSorting::mergeSortStudentsByName(arr, visible);
            int idx = FleetSorting::binarySearchStudentByName(arr, visible, target.c_str());
            if (idx != -1) {
                cout << "Found via Binary Search -> ID: " << arr[idx].getId()
                     << " | Bus: " << (arr[idx].isWaiting() ? "WAITLIST" : to_string(arr[idx].getBusId())) << "\n";
            } else {
                cout << "Student not found.\n";
            }
        } else if (choice == 5) {
            if (!requirePermission(currentRole, PERM_REQUEST_STOP_CHANGE)) continue;
            int id = getInteger("Enter student ID: ");
            const Student* existing = students.findStudent(id);
            if (existing == nullptr) {
                cout << "Student not found.\n";
                continue;
            }
            if (currentRole == ROLE_PARENT && existing->getParentId() != currentUserId) {
                cout << "Access denied: Parents can only modify their own registered children.\n";
                continue;
            }
            int newStop = getInteger("Enter new home stop ID: ");
            if (transport.requestStopChange(students, buses, routing, id, newStop)) {
                const Student* s = students.findStudent(id);
                cout << "Stop updated! Assigned stop: " << s->getAssignedStopId()
                     << " | Bus: " << (s->isWaiting() ? "WAITLIST" : to_string(s->getBusId())) << "\n";
            } else {
                cout << "Stop change failed (invalid student or unreachable stop).\n";
            }
        } else if (choice == 6) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int qIds[MAX_STUDENTS];
            int qn = transport.getWaitingStudentIds(qIds, MAX_STUDENTS);
            cout << "Waiting queue (" << qn << "): ";
            for (int i = 0; i < qn; i++) {
                cout << qIds[i] << (i + 1 < qn ? ", " : "");
            }
            cout << "\n";
        } else if (choice == 7) {
            if (!requirePermission(currentRole, PERM_MANAGE_USERS)) continue;
            int id = getInteger("Enter student ID to remove: ");
            if (transport.removeStudent(students, buses, routing, id)) {
                cout << "Student removed and waiting queue checked for promotion.\n";
            } else {
                cout << "Student not found.\n";
            }
        }
    } while (choice != 0);
}

void accountMenu(Role currentRole, int currentUserId, AccountManager& accounts) {
    int choice;
    do {
        cout << "\n===== ACCOUNT MANAGEMENT =====\n";
        cout << "1. Register Account\n";
        cout << "2. View Users Sorted by ID (BST In-Order)\n";
        cout << "3. Search Account by ID\n";
        cout << "4. Delete Account\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");
        if (choice == 1) {
            if (!requirePermission(currentRole, PERM_MANAGE_USERS)) continue;
            int id = getInteger("Enter user ID: ");
            string name = getText("Enter full name: ");
            string username = getText("Enter username: ");
            string password = getText("Enter password: ");
            string roleStr = getText("Enter role (Parent/Driver/Admin): ");
            Role r = ROLE_PARENT;
            if (!parseRoleString(roleStr.c_str(), r)) {
                cout << "Invalid role. Use Parent, Driver, or Admin.\n";
            } else if (accounts.registerUser(id, name.c_str(), username.c_str(), password.c_str(), r)) {
                cout << "Account registered.\n";
            } else {
                cout << "Registration failed (duplicate ID/username or invalid fields).\n";
            }
        } else if (choice == 2) {
            if (!requirePermission(currentRole, PERM_MANAGE_USERS)) continue;
            UserBST bst;
            bst.buildFromAccountManager(accounts);
            Account sorted[MAX_USERS];
            int n = bst.inOrder(sorted, MAX_USERS);
            for (int i = 0; i < n; i++) {
                cout << "ID: " << sorted[i].getId()
                     << " | Name: " << sorted[i].getName()
                     << " | Username: " << sorted[i].getUsername()
                     << " | Role: " << sorted[i].getRoleName() << "\n";
            }
        } else if (choice == 3) {
            if (!requirePermission(currentRole, PERM_MANAGE_USERS)) continue;
            int id = getInteger("Enter user ID: ");
            const Account* a = accounts.findAccount(id);
            if (a != nullptr) {
                cout << "ID: " << a->getId() << " | Name: " << a->getName()
                     << " | Username: " << a->getUsername()
                     << " | Role: " << a->getRoleName() << "\n";
            } else {
                cout << "Account not found.\n";
            }
        } else if (choice == 4) {
            if (!requirePermission(currentRole, PERM_MANAGE_USERS)) continue;
            int id = getInteger("Enter user ID: ");
            if (id == currentUserId) {
                cout << "Cannot delete the currently logged-in account.\n";
            } else if (accounts.deleteAccount(id)) {
                cout << "Account deleted.\n";
            } else {
                cout << "Account not found.\n";
            }
        }
    } while (choice != 0);
}

void fleetMenu(
    Role currentRole,
    StudentManager& students,
    BusManager& buses,
    RoutingEngine& routing,
    TransportService& transport
) {
    int choice;
    do {
        cout << "\n===== FLEET MANAGEMENT =====\n";
        cout << "1. Add Bus (Auto-Promotes Waitlist)\n";
        cout << "2. View All Buses (Merge Sorted by Load)\n";
        cout << "3. Search Bus\n";
        cout << "4. Remove Bus\n";
        cout << "5. Assign Driver\n";
        cout << "6. Update Bus Availability\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");
        if (choice == 1) {
            if (!requirePermission(currentRole, PERM_MANAGE_FLEET_PLAN)) continue;
            int id = getInteger("Enter bus ID: ");
            string reg = getText("Enter registration number: ");
            int cap = getInteger("Enter bus capacity: ");
            int drv = getInteger("Enter driver ID (-1 if unassigned): ");
            if (transport.addBusAndPromote(students, buses, routing, Bus(id, reg.c_str(), cap, drv))) {
                cout << "Bus added and waitlist promoted where seats allowed.\n";
            } else {
                cout << "Could not add bus.\n";
            }
        } else if (choice == 2) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int n = buses.getTotalBuses();
            if (n == 0) {
                cout << "No buses found.\n";
                continue;
            }
            Bus arr[MAX_BUSES];
            for (int i = 0; i < n; i++) arr[i] = *buses.getBusAt(i);
            FleetSorting::mergeSortBusesByLoad(arr, n);
            for (int i = 0; i < n; i++) {
                cout << "Bus ID: " << arr[i].getId()
                     << " | Reg: " << arr[i].getRegistrationNumber()
                     << " | Load: " << arr[i].getOccupied() << "/" << arr[i].getCapacity()
                     << " (" << arr[i].getLoadPercent() << "%)"
                     << " | Driver: " << arr[i].getDriverId()
                     << " | " << (arr[i].isAvailable() ? "Available" : "Unavailable") << "\n";
            }
        } else if (choice == 3) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int id = getInteger("Enter bus ID: ");
            const Bus* b = buses.findBus(id);
            if (b != nullptr) {
                cout << "Bus " << b->getId() << " (" << b->getRegistrationNumber()
                     << ") Load: " << b->getOccupied() << "/" << b->getCapacity() << "\n";
            } else {
                cout << "Bus not found.\n";
            }
        } else if (choice == 4) {
            if (!requirePermission(currentRole, PERM_MANAGE_FLEET_PLAN)) continue;
            int id = getInteger("Enter bus ID: ");
            if (transport.removeBusAndReassign(students, buses, routing, id)) {
                cout << "Bus removed and riders reassigned/waitlisted.\n";
            } else {
                cout << "Bus not found.\n";
            }
        } else if (choice == 5) {
            if (!requirePermission(currentRole, PERM_MANAGE_FLEET_PLAN)) continue;
            int bId = getInteger("Enter bus ID: ");
            int dId = getInteger("Enter driver ID: ");
            cout << (buses.assignDriver(bId, dId) ? "Driver assigned.\n" : "Failed.\n");
        } else if (choice == 6) {
            if (!requirePermission(currentRole, PERM_MANAGE_FLEET_PLAN)) continue;
            int bId = getInteger("Enter bus ID: ");
            int st = getInteger("1. Available  2. Unavailable: ");
            cout << (buses.updateAvailability(bId, st == 1) ? "Updated.\n" : "Failed.\n");
        }
    } while (choice != 0);
}

void routingMenu(
    Role currentRole,
    RoutingEngine& routing,
    const StudentManager& students,
    CircularList& activeRouteCycle,
    int& activeRouteDistanceKm
) {
    int choice;
    do {
        cout << "\n===== ROUTING & ROAD CLOSURE =====\n";
        cout << "1. Add Stop\n";
        cout << "2. Remove Stop\n";
        cout << "3. Add Road\n";
        cout << "4. Remove Road\n";
        cout << "5. Report / Close Blocked Road (Shows Extra km & BFS Check)\n";
        cout << "6. Reopen Road\n";
        cout << "7. View All Stops & Roads\n";
        cout << "8. Shortest Path (MinHeap Dijkstra)\n";
        cout << "9. Check BFS Connectivity\n";
        cout << "10. Plan Greedy Route (Admin)\n";
        cout << "11. Critical Roads (Tarjan's Bridges)\n";
        cout << "12. Compare Greedy vs Recursive Brute-Force (<=8 Stops)\n";
        cout << "13. View Today's Planned Route\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");
        if (choice == 1) {
            if (!requirePermission(currentRole, PERM_MANAGE_MAP)) continue;
            int id = getInteger("Stop ID: ");
            string name = getText("Stop name: ");
            int x = getInteger("X: ");
            int y = getInteger("Y: ");
            cout << (routing.addStop(id, name.c_str(), x, y) ? "Stop added.\n" : "Failed.\n");
        } else if (choice == 2) {
            if (!requirePermission(currentRole, PERM_MANAGE_MAP)) continue;
            int id = getInteger("Stop ID to remove: ");
            cout << (routing.removeStop(id) ? "Stop removed.\n" : "Stop not found.\n");
        } else if (choice == 3) {
            if (!requirePermission(currentRole, PERM_MANAGE_MAP)) continue;
            int a = getInteger("Stop A: ");
            int b = getInteger("Stop B: ");
            int km = getInteger("Distance (km): ");
            cout << (routing.addRoad(a, b, km) ? "Road added.\n" : "Failed.\n");
        } else if (choice == 4) {
            if (!requirePermission(currentRole, PERM_MANAGE_MAP)) continue;
            int a = getInteger("Stop A: ");
            int b = getInteger("Stop B: ");
            cout << (routing.removeRoad(a, b) ? "Road removed.\n" : "Road not found.\n");
        } else if (choice == 5) {
            if (!requirePermission(currentRole, PERM_REPORT_BLOCKED_ROAD)) continue;
            int a = getInteger("Stop A: ");
            int b = getInteger("Stop B: ");
            int depot = getInteger("Depot stop ID (e.g. 1): ");
            RerouteReport rpt{};
            if (StorageManager::reportBlockedRoad(routing, a, b, depot, students, rpt)) {
                cout << "Road closed.\n";
                if (rpt.unreachableCount > 0) {
                    cout << "WARNING! Unreachable stops from depot: ";
                    for (int i = 0; i < rpt.unreachableCount; i++) {
                        cout << rpt.unreachableStops[i] << (i + 1 < rpt.unreachableCount ? ", " : "");
                    }
                    cout << "\n";
                }
                if (rpt.rerouted) {
                    cout << "Old distance: " << rpt.oldDistanceKm << " km -> New distance: "
                         << rpt.newDistanceKm << " km (Extra: +" << rpt.extraDistanceKm << " km)\n";
                    printPath(rpt.newRoute);
                } else {
                    cout << "Route could not be completed because one or more active stops are unreachable.\n";
                }
            } else {
                cout << "Road not found.\n";
            }
        } else if (choice == 6) {
            if (!requirePermission(currentRole, PERM_MANAGE_MAP)) continue;
            int a = getInteger("Stop A: ");
            int b = getInteger("Stop B: ");
            cout << (routing.openRoad(a, b) ? "Road reopened.\n" : "Road not found.\n");
        } else if (choice == 7) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            cout << "\n--- Stops (" << routing.stopCount() << ") ---\n";
            for (int i = 0; i < routing.stopCount(); i++) {
                int id, x, y;
                char name[MAX_NAME];
                if (routing.getStopAt(i, id, name, x, y)) {
                    cout << id << ": " << name << " (" << x << ", " << y
                         << ") | Students: " << students.studentsAtStop(id) << "\n";
                }
            }
            cout << "--- Roads (" << routing.roadCount() << ") ---\n";
            for (int i = 0; i < routing.roadCount(); i++) {
                int a, b, km;
                bool closed;
                if (routing.getRoad(i, a, b, km, closed)) {
                    cout << a << " <-> " << b << " : " << km << " km"
                         << (closed ? " [CLOSED]" : "") << "\n";
                }
            }
        } else if (choice == 8) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int from = getInteger("From stop ID: ");
            int to = getInteger("To stop ID: ");
            Path p = routing.shortestPath(from, to);
            if (p.found) printPath(p);
            else cout << "No open path.\n";
        } else if (choice == 9) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int a = getInteger("Stop A: ");
            int b = getInteger("Stop B: ");
            cout << (routing.isReachable(a, b) ? "Connected (BFS).\n" : "Unreachable!\n");
        } else if (choice == 10) {
            if (!requirePermission(currentRole, PERM_MANAGE_FLEET_PLAN)) continue;
            int depot = getInteger("Depot stop ID (e.g. 1): ");
            int stopIds[MAX_STOPS], counts[MAX_STOPS];
            int n = 0;
            for (int i = 0; i < routing.stopCount() && n < MAX_STOPS; i++) {
                int id, x, y;
                char name[MAX_NAME];
                if (routing.getStopAt(i, id, name, x, y) && id != depot) {
                    stopIds[n] = id;
                    counts[n] = students.studentsAtStop(id);
                    n++;
                }
            }
            Path p{};
            if (routing.planRouteForStudents(depot, stopIds, counts, n, p, &activeRouteCycle)) {
                activeRouteDistanceKm = p.distance;
                cout << "Planned Greedy Route (CircularList size " << activeRouteCycle.size() << "):\n";
                printPath(p);
            } else {
                cout << "Could not plan route.\n";
            }
        } else if (choice == 11) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int a[MAX_STOPS], b[MAX_STOPS];
            int c = routing.criticalRoads(a, b);
            cout << "Critical roads (Tarjan): " << c << "\n";
            for (int i = 0; i < c; i++) {
                cout << "  Stop " << a[i] << " <-> Stop " << b[i] << "\n";
            }
        } else if (choice == 12) {
            if (!requirePermission(currentRole, PERM_MANAGE_FLEET_PLAN)) continue;
            int depot = getInteger("Depot stop ID: ");
            int n = getInteger("Number of stops (1-8): ");
            if (n < 1 || n > 8) {
                cout << "Invalid count: must be between 1 and 8.\n";
                continue;
            }
            int stopIds[8];
            for (int i = 0; i < n; i++) stopIds[i] = getInteger("Stop ID: ");
            int gKm = 0, oKm = 0, gap = 0;
            Path gOut{}, oOut{};
            RouteCompareStatus st = routing.compareGreedyVsBruteForceEx(
                depot, stopIds, n, gKm, oKm, gap, gOut, oOut);
            if (st == CMP_OK) {
                cout << "Greedy: " << gKm << " km | Optimal (Brute-Force): " << oKm
                     << " km | Gap: " << gap << " km\n";
            } else if (st == CMP_INVALID_DEPOT) {
                cout << "Comparison failed: depot stop ID does not exist.\n";
            } else if (st == CMP_INVALID_STOP) {
                cout << "Comparison failed: one or more stop IDs do not exist.\n";
            } else if (st == CMP_DEPOT_IN_LIST) {
                cout << "Comparison failed: target stop list cannot include the depot.\n";
            } else if (st == CMP_DUPLICATE_STOP) {
                cout << "Comparison failed: target stop list contains duplicate stop IDs.\n";
            } else if (st == CMP_NO_ROUTE) {
                cout << "Comparison failed: no valid open-road route reaches all selected stops.\n";
            } else {
                cout << "Comparison failed: invalid stop count.\n";
            }
        } else if (choice == 13) {
            if (!requirePermission(currentRole, PERM_VIEW_ROUTE)) continue;
            if (activeRouteCycle.isEmpty()) {
                cout << "No active route planned yet.\n";
            } else {
                int arr[MAX_STOPS];
                int len = activeRouteCycle.toArray(arr, MAX_STOPS);
                cout << "Today's Route: ";
                for (int i = 0; i < len; i++) {
                    cout << arr[i] << (i + 1 < len ? " -> " : "");
                }
                cout << "\nTotal distance: " << activeRouteDistanceKm << " km | Est. time: "
                     << RoutingEngine::estimateMinutes(activeRouteDistanceKm) << " min\n";
            }
        }
    } while (choice != 0);
}

void tripMenu(
    Role currentRole,
    int currentUserId,
    TripManager& trips,
    StudentManager& students,
    const CircularList& activeRouteCycle,
    int activeRouteDistanceKm
) {
    int choice;
    do {
        cout << "\n===== DAILY TRIP & LOGS =====\n";
        cout << "1. Start Trip (Loads Circular Route into ArrayQueue)\n";
        cout << "2. Advance to Next Stop\n";
        cout << "3. Mark Pickup / Drop / Absent\n";
        cout << "4. Undo Last Mark (LinkedStack)\n";
        cout << "5. Complete Trip & Log\n";
        cout << "6. Browse Trip History (Doubly Linked List)\n";
        cout << "7. Sort Trip Log by Date (Quick Sort)\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");
        if (choice == 1) {
            if (!requirePermission(currentRole, PERM_MARK_TRIP)) continue;
            if (activeRouteCycle.isEmpty()) {
                cout << "Plan a route first in Routing Management (option 10).\n";
                continue;
            }
            int busId = getInteger("Bus ID: ");
            string date = getText("Date (YYYY-MM-DD): ");
            if (trips.startTrip(busId, currentUserId, activeRouteCycle, activeRouteDistanceKm, date.c_str())) {
                cout << "Trip started! Current stop: " << trips.currentStop()
                     << " (" << trips.remainingStopCount() << " remaining)\n";
            } else {
                cout << "Failed to start trip.\n";
            }
        } else if (choice == 2) {
            if (!requirePermission(currentRole, PERM_MARK_TRIP)) continue;
            int doneStop = trips.advanceStop();
            if (doneStop != -1) {
                cout << "Departed stop " << doneStop << ". Next stop: " << trips.currentStop() << "\n";
            } else {
                cout << "No remaining stops in active trip.\n";
            }
        } else if (choice == 3) {
            if (!requirePermission(currentRole, PERM_MARK_TRIP)) continue;
            int sid = getInteger("Student ID: ");
            int m = getInteger("1. Pickup  2. Drop  3. Absent: ");
            bool ok = false;
            if (m == 1) ok = trips.markPickup(students, sid);
            else if (m == 2) ok = trips.markDrop(students, sid);
            else if (m == 3) ok = trips.markAbsent(students, sid);
            cout << (ok ? "Marked.\n" : "Failed (check active trip and student ID).\n");
        } else if (choice == 4) {
            if (!requirePermission(currentRole, PERM_MARK_TRIP)) continue;
            cout << (trips.undo(students) ? "Last mark undone.\n" : "Nothing to undo.\n");
        } else if (choice == 5) {
            if (!requirePermission(currentRole, PERM_MARK_TRIP)) continue;
            cout << (trips.completeTrip() ? "Trip completed and logged.\n" : "No active trip.\n");
        } else if (choice == 6) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            TripLog& log = trips.getLog();
            if (log.isEmpty()) {
                cout << "No completed trips logged.\n";
                continue;
            }
            log.resetToHead();
            int nav = 1;
            while (nav != 0) {
                const TripRecord* r = log.current();
                if (r != nullptr) {
                    cout << "\nTrip #" << r->tripId << " | Date: " << r->date
                         << " | Bus: " << r->busId << " | Dist: " << r->distanceKm << " km"
                         << " | Pickup: " << r->pickedUp << " Drop: " << r->dropped
                         << " Absent: " << r->absent << "\n";
                }
                nav = getInteger("1. Next  2. Prev  0. Exit browser: ");
                if (nav == 1 && !log.moveNext()) cout << "(Already at newest trip)\n";
                if (nav == 2 && !log.movePrev()) cout << "(Already at oldest trip)\n";
            }
        } else if (choice == 7) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            trips.getLog().quickSortByDate();
            cout << "Trip log sorted chronologically via Quick Sort.\n";
        }
    } while (choice != 0);
}

void searchAndReportsMenu(
    Role currentRole,
    const RoutingEngine& routing,
    const StudentManager& students,
    const BusManager& buses,
    const AccountManager& accounts,
    const TripLog& log
) {
    int choice;
    do {
        cout << "\n===== SEARCH & REPORTS =====\n";
        cout << "1. Prefix Search (Trie: Stops / Students / Users)\n";
        cout << "2. Top-K Busiest Stops (MaxHeap)\n";
        cout << "3. Top-K Most Overloaded Buses (MaxHeap)\n";
        cout << "4. Longest Logged Routes\n";
        cout << "5. Users in Sorted ID Order (BST In-Order)\n";
        cout << "0. Back\n";

        choice = getInteger("Enter choice: ");
        if (choice == 1) {
            if (!requirePermission(currentRole, PERM_SEARCH_PREFIX)) continue;
            int cat = getInteger("1. Stops  2. Students  3. Users: ");
            string prefix = getText("Enter prefix: ");
            TrieMatch matches[MAX_STUDENTS];
            int count = 0;
            if (cat == 1) count = PrefixSearchService::searchStops(routing, prefix.c_str(), matches, MAX_STUDENTS);
            else if (cat == 2) count = PrefixSearchService::searchStudents(students, prefix.c_str(), matches, MAX_STUDENTS);
            else if (cat == 3) count = PrefixSearchService::searchUsers(accounts, prefix.c_str(), matches, MAX_STUDENTS);
            cout << "Matches (" << count << "):\n";
            for (int i = 0; i < count; i++) {
                cout << "  [" << matches[i].id << "] " << matches[i].name << "\n";
            }
        } else if (choice == 2) {
            if (!requirePermission(currentRole, PERM_VIEW_REPORTS)) continue;
            int k = getInteger("K: ");
            MaxHeap::Record out[MAX_STOPS];
            int got = ReportManager::topKBusiestStops(routing, students, k, out, MAX_STOPS);
            for (int i = 0; i < got; i++) {
                cout << "#" << (i + 1) << " Stop " << out[i].id << " (" << out[i].label
                     << "): " << out[i].value << " students\n";
            }
        } else if (choice == 3) {
            if (!requirePermission(currentRole, PERM_VIEW_REPORTS)) continue;
            int k = getInteger("K: ");
            MaxHeap::Record out[MAX_BUSES];
            int got = ReportManager::topKOverloadedBuses(buses, k, out, MAX_BUSES);
            for (int i = 0; i < got; i++) {
                cout << "#" << (i + 1) << " Bus " << out[i].id << " (" << out[i].label
                     << "): " << out[i].value << "% (" << out[i].extra << " riders)\n";
            }
        } else if (choice == 4) {
            if (!requirePermission(currentRole, PERM_VIEW_LIMITED_REPORTS)) continue;
            int k = getInteger("K: ");
            TripRecord out[MAX_TRIPS];
            int got = log.getLongestTrips(out, k);
            for (int i = 0; i < got; i++) {
                cout << "#" << (i + 1) << " Trip " << out[i].tripId << " (" << out[i].date
                     << ", Bus " << out[i].busId << "): " << out[i].distanceKm << " km\n";
            }
        } else if (choice == 5) {
            if (!requirePermission(currentRole, PERM_VIEW_REPORTS)) continue;
            UserBST bst;
            bst.buildFromAccountManager(accounts);
            Account out[MAX_USERS];
            int n = bst.inOrder(out, MAX_USERS);
            for (int i = 0; i < n; i++) {
                cout << "ID " << out[i].getId() << " | " << out[i].getName()
                     << " (" << out[i].getRoleName() << ")\n";
            }
        }
    } while (choice != 0);
}

int main() {
    StudentManager students;
    AccountManager accounts;
    RoutingEngine routing;
    BusManager buses;
    TransportService transport;
    TripManager trips;

    StorageManager::loadAll(routing, accounts, students, buses, trips.getLog(), transport, "data");
    StorageManager::seedDefaultAdminIfEmpty(accounts);

    CircularList activeRouteCycle;
    int activeRouteDistanceKm = 0;

    // Seed initial active route if stops exist
    if (routing.stopCount() > 1) {
        int stopIds[MAX_STOPS], counts[MAX_STOPS], n = 0;
        for (int i = 0; i < routing.stopCount() && n < MAX_STOPS; i++) {
            int id, x, y;
            char name[MAX_NAME];
            if (routing.getStopAt(i, id, name, x, y) && id != 1) {
                stopIds[n] = id;
                counts[n] = students.studentsAtStop(id);
                n++;
            }
        }
        Path p{};
        if (routing.planRouteForStudents(1, stopIds, counts, n, p, &activeRouteCycle)) {
            activeRouteDistanceKm = p.distance;
        }
    }

    while (true) {
        cout << "\n====================================\n";
        cout << "   ROUTESPHERE - LOGIN GATE\n";
        cout << "====================================\n";
        cout << "1. Login\n";
        cout << "2. Register New Parent Account\n";
        cout << "0. Exit\n";
        int authChoice = getInteger("Enter choice: ");
        if (authChoice == 0) {
            break;
        }
        if (authChoice == 2) {
            int id = getInteger("User ID: ");
            string name = getText("Full Name: ");
            string user = getText("Username: ");
            string pass = getText("Password: ");
            if (accounts.registerUser(id, name.c_str(), user.c_str(), pass.c_str(), ROLE_PARENT)) {
                accounts.saveToFile("data/users.txt");
                cout << "Parent account registered! Please log in.\n";
            } else {
                cout << "Registration failed (duplicate ID/username or blank fields).\n";
            }
            continue;
        }
        if (authChoice != 1) {
            continue;
        }

        string user = getText("Username: ");
        string pass = getText("Password: ");
        Role currentRole = ROLE_PARENT;
        int currentUserId = -1;
        if (!accounts.login(user.c_str(), pass.c_str(), currentRole, currentUserId)) {
            cout << "Invalid username or password.\n";
            continue;
        }

        cout << "Logged in as " << user << " [" << roleToString(currentRole) << "]\n";

        int choice;
        do {
            cout << "\n====================================\n";
            cout << " SCHOOL BUS ROUTE MANAGEMENT (" << roleToString(currentRole) << ")\n";
            cout << "====================================\n";
            cout << "1. Student Management\n";
            cout << "2. Account Management (Admin)\n";
            cout << "3. Routing & Road Closures\n";
            cout << "4. Fleet Management\n";
            cout << "5. Daily Trip & Logs\n";
            cout << "6. Search & Reports\n";
            cout << "7. Save All Data (Admin)\n";
            cout << "0. Logout\n";

            choice = getInteger("Enter choice: ");
            if (choice == 1) studentMenu(currentRole, currentUserId, students, buses, routing, transport);
            else if (choice == 2) accountMenu(currentRole, currentUserId, accounts);
            else if (choice == 3) routingMenu(currentRole, routing, students, activeRouteCycle, activeRouteDistanceKm);
            else if (choice == 4) fleetMenu(currentRole, students, buses, routing, transport);
            else if (choice == 5) tripMenu(currentRole, currentUserId, trips, students, activeRouteCycle, activeRouteDistanceKm);
            else if (choice == 6) searchAndReportsMenu(currentRole, routing, students, buses, accounts, trips.getLog());
            else if (choice == 7) {
                if (requirePermission(currentRole, PERM_SAVE_LOAD)) {
                    cout << (StorageManager::saveAll(routing, accounts, students, buses, trips.getLog(), "data")
                             ? "All data saved to data/.\n"
                             : "Warning: partial save failure.\n");
                }
            }
        } while (choice != 0);

        if (currentRole == ROLE_ADMIN) {
            StorageManager::saveAll(routing, accounts, students, buses, trips.getLog(), "data");
        }
    }

    return 0;
}
