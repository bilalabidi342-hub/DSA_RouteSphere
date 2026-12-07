
#ifndef BUS_MANAGER_H
#define BUS_MANAGER_H

#include "bus.h"
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

class BusManager
{
private:
    std::vector<Bus> buses;

public:
    bool addBus(Bus bus)
    {
        if (bus.getId() <= 0 ||
            bus.getRegistrationNumber().empty() ||
            bus.getCapacity() <= 0)
        {
            return false;
        }

        for (int i = 0; i < static_cast<int>(buses.size()); i++)
        {
            if (buses[i].getId() == bus.getId() ||
                buses[i].getRegistrationNumber() == bus.getRegistrationNumber())
            {
                return false;
            }
        }

        buses.push_back(bus);
        return true;
    }

    bool removeBus(int id)
    {
        for (int i = 0; i < static_cast<int>(buses.size()); i++)
        {
            if (buses[i].getId() == id)
            {
                buses.erase(buses.begin() + i);
                return true;
            }
        }

        return false;
    }

    Bus* findBus(int id)
    {
        for (int i = 0; i < static_cast<int>(buses.size()); i++)
        {
            if (buses[i].getId() == id)
                return &buses[i];
        }

        return nullptr;
    }

    bool assignDriver(int busId, int driverId)
    {
        if (driverId <= 0)
            return false;

        Bus* bus = findBus(busId);

        if (bus == nullptr)
            return false;

        bus->setDriverId(driverId);
        return true;
    }

    bool updateAvailability(int busId, bool status)
    {
        Bus* bus = findBus(busId);

        if (bus == nullptr)
            return false;

        bus->setAvailability(status);
        return true;
    }

    int getTotalBuses() const
    {
        return static_cast<int>(buses.size());
    }

    Bus* getBusAt(int index)
    {
        if (index < 0 || index >= static_cast<int>(buses.size()))
            return nullptr;

        return &buses[index];
    }

    bool saveToFile(const std::string& filename)
    {
        std::ofstream file(filename);

        if (!file.is_open())
            return false;

        for (const Bus& bus : buses)
        {
            file << bus.getId() << " "
                 << std::quoted(bus.getRegistrationNumber()) << " "
                 << bus.getCapacity() << " "
                 << bus.getDriverId() << " "
                 << bus.isAvailable() << "\n";
        }

        return file.good();
    }

    bool loadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);

        if (!file.is_open())
            return false;

        std::vector<Bus> loadedBuses;

        int id, capacity, driverId;
        bool available;
        std::string registration;

        while (file >> id >> std::quoted(registration)
                    >> capacity >> driverId >> available)
        {
            if (id <= 0 || registration.empty() || capacity <= 0)
                return false;

            for (const Bus& existing : loadedBuses)
            {
                if (existing.getId() == id ||
                    existing.getRegistrationNumber() == registration)
                {
                    return false;
                }
            }

            Bus bus(id, registration, capacity, driverId);
            bus.setAvailability(available);
            loadedBuses.push_back(bus);
        }

        if (!file.eof())
            return false;

        buses = loadedBuses;
        return true;
    }
};

#endif
