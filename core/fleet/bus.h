#ifndef BUS_H
#define BUS_H

#include "../common.h"
#include <cstring>

class Bus {
private:
    int id;
    char registrationNumber[MAX_REG];
    int capacity;
    int occupied;
    int driverId;
    bool available;

    static void safeCopy(char* dst, int cap, const char* src) {
        if (src == nullptr) {
            dst[0] = '\0';
            return;
        }
        std::strncpy(dst, src, static_cast<size_t>(cap - 1));
        dst[cap - 1] = '\0';
    }

public:
    Bus() : id(0), capacity(0), occupied(0), driverId(-1), available(true) {
        registrationNumber[0] = '\0';
    }

    Bus(int busId, const char* registration, int busCapacity, int assignedDriver, int currentOccupied = 0)
        : id(busId), capacity(busCapacity), occupied(currentOccupied), driverId(assignedDriver), available(true) {
        safeCopy(registrationNumber, MAX_REG, registration);
    }

    int getId() const { return id; }
    const char* getRegistrationNumber() const { return registrationNumber; }
    int getCapacity() const { return capacity; }
    int getOccupied() const { return occupied; }
    int getDriverId() const { return driverId; }
    bool isAvailable() const { return available; }

    int freeSeats() const {
        int diff = capacity - occupied;
        return diff > 0 ? diff : 0;
    }

    bool hasFreeSeat() const {
        return available && occupied < capacity;
    }

    int getLoadPercent() const {
        if (capacity <= 0) {
            return 0;
        }
        return (occupied * 100) / capacity;
    }

    void setDriverId(int newDriverId) { driverId = newDriverId; }
    void setAvailability(bool status) { available = status; }

    bool setOccupied(int count) {
        if (count < 0 || count > capacity) {
            return false;
        }
        occupied = count;
        return true;
    }

    bool incrementOccupied() {
        if (occupied >= capacity) {
            return false;
        }
        occupied++;
        return true;
    }

    bool decrementOccupied() {
        if (occupied <= 0) {
            return false;
        }
        occupied--;
        return true;
    }
};

#endif
