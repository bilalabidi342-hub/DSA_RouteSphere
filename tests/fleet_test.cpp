
#include <iostream>
#include "../core/fleet/bus_manager.h"

using namespace std;

int main()
{
    BusManager manager;

    cout << "===== FLEET MANAGEMENT TEST =====\n";

    Bus bus1(101, "LEA-1234", 30, 501);
    Bus bus2(102, "LEB-5678", 40, 502);

    cout << "\nAdding buses:\n";

    cout << "Bus 101: "
         << (manager.addBus(bus1) ? "Added" : "Failed") << endl;

    cout << "Bus 102: "
         << (manager.addBus(bus2) ? "Added" : "Failed") << endl;

    cout << "Total buses: " << manager.getTotalBuses() << endl;

    cout << "\nTesting duplicate ID:\n";

    Bus duplicateBus(101, "LEC-9999", 25, 503);

    cout << (manager.addBus(duplicateBus) ? "Added" : "Rejected")
         << endl;

    cout << "\nSearching for bus 101:\n";

    Bus* foundBus = manager.findBus(101);

    if (foundBus != nullptr)
    {
        cout << "Registration: "
             << foundBus->getRegistrationNumber() << endl;

        cout << "Capacity: "
             << foundBus->getCapacity() << endl;

        cout << "Driver ID: "
             << foundBus->getDriverId() << endl;
    }

    cout << "\nChanging driver:\n";

    manager.assignDriver(101, 600);

    cout << "New driver ID: "
         << manager.findBus(101)->getDriverId() << endl;

    cout << "\nChanging availability:\n";

    manager.updateAvailability(101, false);

    cout << "Bus available: "
         << (manager.findBus(101)->isAvailable() ? "Yes" : "No")
         << endl;

    cout << "\nRemoving bus 102:\n";

    cout << (manager.removeBus(102) ? "Removed" : "Not found") << endl;

    cout << "Total buses: " << manager.getTotalBuses() << endl;

    return 0;
}
