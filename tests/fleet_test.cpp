#include <cassert>
#include <iostream>
#include <cstring>
#include <cstdio>

#include "../core/fleet/bus_manager.h"

int main() {
    BusManager manager;

    Bus bus1(101, "LEA-1234", 30, 501);
    Bus bus2(102, "LEB-5678", 40, 502);

    assert(manager.addBus(bus1));
    assert(manager.addBus(bus2));
    assert(manager.getTotalBuses() == 2);

    // Reject duplicate ID and duplicate registration
    assert(!manager.addBus(Bus(101, "LEC-9999", 25, 503)));
    assert(!manager.addBus(Bus(103, "LEA-1234", 25, 503)));

    Bus* foundBus = manager.findBus(101);
    assert(foundBus != nullptr);
    assert(std::strcmp(foundBus->getRegistrationNumber(), "LEA-1234") == 0);
    assert(foundBus->getCapacity() == 30);
    assert(foundBus->getDriverId() == 501);

    assert(manager.assignDriver(101, 600));
    assert(manager.findBus(101)->getDriverId() == 600);

    // Seat allocation & freeing
    assert(manager.allocateSeat(101));
    assert(manager.allocateSeat(101));
    assert(manager.busLoad(101) == 2);
    assert(manager.freeSeat(101));
    assert(manager.busLoad(101) == 1);

    // Availability
    assert(manager.updateAvailability(101, false));
    assert(!manager.findBus(101)->isAvailable());
    assert(!manager.allocateSeat(101));
    assert(manager.findFirstBusWithFreeSeat() == 102);

    // Persistence round-trip
    const char* tmpBuses = "/tmp/test_routesphere_buses.txt";
    assert(manager.saveToFile(tmpBuses));
    BusManager loaded;
    assert(loaded.loadFromFile(tmpBuses));
    assert(loaded.getTotalBuses() == 2);
    assert(loaded.busLoad(101) == 1);
    assert(!loaded.findBus(101)->isAvailable());
    std::remove(tmpBuses);

    assert(loaded.removeBus(102));
    assert(loaded.getTotalBuses() == 1);
    assert(loaded.findBus(102) == nullptr);

    std::cout << "fleet_test PASSED all assertions!\n";
    return 0;
}
