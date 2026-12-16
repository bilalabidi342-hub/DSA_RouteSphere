#ifndef BUS_MANAGER_H
#define BUS_MANAGER_H

#include "bus.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <string>

class BusManager {
private:
    Bus buses[MAX_BUSES];
    int totalBuses;

public:
    BusManager() : totalBuses(0) {}

    static bool isBlank(const char* s) {
        if (s == nullptr || s[0] == '\0') return true;
        for (int i = 0; s[i] != '\0'; i++) {
            if (!std::isspace(static_cast<unsigned char>(s[i]))) return false;
        }
        return true;
    }

    bool addBus(const Bus& bus) {
        if (bus.getId() <= 0 ||
            isBlank(bus.getRegistrationNumber()) ||
            bus.getCapacity() <= 0 ||
            bus.getOccupied() < 0 ||
            bus.getOccupied() > bus.getCapacity()) {
            return false;
        }
        if (totalBuses >= MAX_BUSES) {
            return false;
        }

        for (int i = 0; i < totalBuses; i++) {
            if (buses[i].getId() == bus.getId() ||
                std::strcmp(buses[i].getRegistrationNumber(), bus.getRegistrationNumber()) == 0) {
                return false;
            }
        }

        buses[totalBuses++] = bus;
        return true;
    }

    bool removeBus(int id) {
        for (int i = 0; i < totalBuses; i++) {
            if (buses[i].getId() == id) {
                for (int j = i; j < totalBuses - 1; j++) {
                    buses[j] = buses[j + 1];
                }
                totalBuses--;
                return true;
            }
        }
        return false;
    }

    Bus* findBus(int id) {
        for (int i = 0; i < totalBuses; i++) {
            if (buses[i].getId() == id) {
                return &buses[i];
            }
        }
        return nullptr;
    }

    const Bus* findBus(int id) const {
        for (int i = 0; i < totalBuses; i++) {
            if (buses[i].getId() == id) {
                return &buses[i];
            }
        }
        return nullptr;
    }

    bool assignDriver(int busId, int driverId) {
        if (driverId <= 0) {
            return false;
        }
        Bus* bus = findBus(busId);
        if (bus == nullptr) {
            return false;
        }
        bus->setDriverId(driverId);
        return true;
    }

    bool updateAvailability(int busId, bool status) {
        Bus* bus = findBus(busId);
        if (bus == nullptr) {
            return false;
        }
        bus->setAvailability(status);
        return true;
    }

    int busLoad(int busId) const {
        const Bus* bus = findBus(busId);
        if (bus == nullptr) {
            return -1;
        }
        return bus->getOccupied();
    }

    bool freeSeat(int busId) {
        Bus* bus = findBus(busId);
        if (bus == nullptr) {
            return false;
        }
        return bus->decrementOccupied();
    }

    int findFirstBusWithFreeSeat() const {
        for (int i = 0; i < totalBuses; i++) {
            if (buses[i].hasFreeSeat()) {
                return buses[i].getId();
            }
        }
        return -1;
    }

    bool allocateSeat(int busId) {
        Bus* bus = findBus(busId);
        if (bus == nullptr || !bus->hasFreeSeat()) {
            return false;
        }
        return bus->incrementOccupied();
    }

    int getTotalBuses() const {
        return totalBuses;
    }

    Bus* getBusAt(int index) {
        if (index < 0 || index >= totalBuses) {
            return nullptr;
        }
        return &buses[index];
    }

    const Bus* getBusAt(int index) const {
        if (index < 0 || index >= totalBuses) {
            return nullptr;
        }
        return &buses[index];
    }

    void clear() {
        totalBuses = 0;
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << totalBuses << '\n';
        for (int i = 0; i < totalBuses; i++) {
            file << buses[i].getId() << ' '
                 << std::quoted(buses[i].getRegistrationNumber()) << ' '
                 << buses[i].getCapacity() << ' '
                 << buses[i].getOccupied() << ' '
                 << buses[i].getDriverId() << ' '
                 << (buses[i].isAvailable() ? 1 : 0) << '\n';
        }

        return file.good();
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        int count = 0;
        if (!(file >> count) || count < 0 || count > MAX_BUSES) {
            return false;
        }

        Bus temp[MAX_BUSES];
        for (int i = 0; i < count; i++) {
            int id = 0, capacity = 0, occupied = 0, driverId = -1, availInt = 1;
            std::string reg;
            if (!(file >> id >> std::quoted(reg) >> capacity >> occupied >> driverId >> availInt)) {
                return false;
            }
            if (id <= 0 || reg.empty() || reg.length() >= MAX_REG ||
                capacity <= 0 || occupied < 0 || occupied > capacity ||
                (availInt != 0 && availInt != 1)) {
                return false;
            }
            for (int j = 0; j < i; j++) {
                if (temp[j].getId() == id ||
                    std::strcmp(temp[j].getRegistrationNumber(), reg.c_str()) == 0) {
                    return false;
                }
            }
            Bus b(id, reg.c_str(), capacity, driverId, occupied);
            b.setAvailability(availInt == 1);
            temp[i] = b;
        }

        std::string extraToken;
        if (file >> extraToken) {
            return false;
        }

        clear();
        for (int i = 0; i < count; i++) {
            addBus(temp[i]);
        }
        return true;
    }
};

#endif
