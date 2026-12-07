
#ifndef BUS_H
#define BUS_H

#include <string>

class Bus
{
private:
    int id;
    std::string registrationNumber;
    int capacity;
    int driverId;
    bool available;

public:
    Bus()
    {
        id = 0;
        registrationNumber = "";
        capacity = 0;
        driverId = -1;
        available = true;
    }

    Bus(int busId, std::string registration, int busCapacity, int assignedDriver)
    {
        id = busId;
        registrationNumber = registration;
        capacity = busCapacity;
        driverId = assignedDriver;
        available = true;
    }

    int getId() const
    {
        return id;
    }

    std::string getRegistrationNumber() const
    {
        return registrationNumber;
    }

    int getCapacity() const
    {
        return capacity;
    }

    int getDriverId() const
    {
        return driverId;
    }

    bool isAvailable() const
    {
        return available;
    }

    void setDriverId(int newDriverId)
    {
        driverId = newDriverId;
    }

    void setAvailability(bool status)
    {
        available = status;
    }
};

#endif
