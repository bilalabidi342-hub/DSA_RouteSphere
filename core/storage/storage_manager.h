#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include "../routing/RoutingEngine.h"
#include "../accounts/account_manager.h"
#include "../students/student_manager.h"
#include "../fleet/bus_manager.h"
#include "../fleet/transport_service.h"
#include "../trips/trip_log.h"
#include <string>

class StorageManager {
public:
    static bool saveAll(
        RoutingEngine& routing,
        const AccountManager& accounts,
        const StudentManager& students,
        const BusManager& buses,
        const TripLog& trips,
        const std::string& dir = "data"
    ) {
        bool ok = true;
        ok = routing.saveToFile(dir + "/map.txt") && ok;
        ok = accounts.saveToFile(dir + "/users.txt") && ok;
        ok = students.saveToFile(dir + "/students.txt") && ok;
        ok = buses.saveToFile(dir + "/buses.txt") && ok;
        ok = trips.saveToFile(dir + "/trips.txt") && ok;
        return ok;
    }

    static bool loadAll(
        RoutingEngine& routing,
        AccountManager& accounts,
        StudentManager& students,
        BusManager& buses,
        TripLog& trips,
        TransportService& transport,
        const std::string& dir = "data"
    ) {
        bool anyLoaded = false;
        if (routing.loadFromFile(dir + "/map.txt")) anyLoaded = true;
        if (accounts.loadFromFile(dir + "/users.txt")) anyLoaded = true;
        if (students.loadFromFile(dir + "/students.txt")) {
            transport.syncWaitingQueueFromStudents(students);
            anyLoaded = true;
        }
        if (buses.loadFromFile(dir + "/buses.txt")) anyLoaded = true;
        if (trips.loadFromFile(dir + "/trips.txt")) anyLoaded = true;
        return anyLoaded;
    }

    static void seedDefaultAdminIfEmpty(AccountManager& accounts) {
        if (accounts.getTotalAccounts() == 0) {
            accounts.registerUser(1, "System Admin", "admin", "admin123", ROLE_ADMIN);
        }
    }

    // Proposal Section 8 contract: reportBlockedRoad
    static bool reportBlockedRoad(
        RoutingEngine& routing,
        int a,
        int b,
        int depotId,
        const StudentManager& students,
        RerouteReport& report
    ) {
        int stopIds[MAX_STOPS];
        int counts[MAX_STOPS];
        int n = 0;

        for (int i = 0; i < routing.stopCount() && n < MAX_STOPS; i++) {
            int id = 0, x = 0, y = 0;
            char name[MAX_NAME];
            if (routing.getStopAt(i, id, name, x, y) && id != depotId) {
                stopIds[n] = id;
                counts[n] = students.studentsAtStop(id);
                n++;
            }
        }

        return routing.closeRoadWithReport(a, b, depotId, stopIds, counts, n, report);
    }
};

#endif
