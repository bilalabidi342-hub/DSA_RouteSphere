
#include "RoutingEngine.h"

#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <climits>
#include <algorithm>

bool RoutingEngine::addStop(int id, const char* name, int x, int y)
{
    return graph.addStop(id, name, x, y);
}

bool RoutingEngine::addRoad(int a, int b, int km)
{
    return graph.addRoad(a, b, km);
}

bool RoutingEngine::closeRoad(int a, int b)
{
    return graph.closeRoad(a, b);
}

bool RoutingEngine::openRoad(int a, int b)
{
    return graph.openRoad(a, b);
}

Path RoutingEngine::shortestPath(int from, int to)
{
    Path result{};

    graph.shortestPath(from, to, result);

    return result;
}

bool RoutingEngine::isReachable(int a, int b)
{
    Path result = shortestPath(a, b);

    return result.found;
}

int RoutingEngine::nearestStop(int fromStop, const int* candidates, int n)
{
    if (n <= 0 || candidates == nullptr)
        return -1;

    int nearest = -1;
    int shortestDistance = -1;

    for (int i = 0; i < n; i++)
    {
        Path result = shortestPath(fromStop, candidates[i]);

        if (result.found)
        {
            if (nearest == -1 || result.distance < shortestDistance)
            {
                nearest = candidates[i];
                shortestDistance = result.distance;
            }
        }
    }

    return nearest;
}

bool RoutingEngine::planRoute(
    int depot,
    const int* stopIds,
    int n,
    Path& out
)
{
    out.len = 0;
    out.distance = 0;
    out.found = false;

    if (n < 0 || n >= MAX_STOPS ||
        (n > 0 && stopIds == nullptr))
    {
        return false;
    }

    Path first = shortestPath(depot, depot);

    if (!first.found)
        return false;

    out.stops[0] = depot;
    out.len = 1;

    int currentStop = depot;

    for (int i = 0; i < n; i++)
    {
        Path segment = shortestPath(currentStop, stopIds[i]);

        if (!segment.found)
        {
            out.len = 0;
            out.distance = 0;
            return false;
        }

        if (out.distance > INT_MAX - segment.distance)
        {
            out.len = 0;
            out.distance = 0;
            return false;
        }

        for (int j = 1; j < segment.len; j++)
        {
            if (out.len >= MAX_STOPS)
            {
                out.len = 0;
                out.distance = 0;
                return false;
            }

            out.stops[out.len] = segment.stops[j];
            out.len++;
        }

        out.distance += segment.distance;
        currentStop = stopIds[i];
    }

    out.found = true;
    return true;
}

int RoutingEngine::criticalRoads(int outA[], int outB[])
{
    return graph.criticalRoads(outA, outB);
}

int RoutingEngine::stopCount() const
{
    return graph.stopCount();
}

bool RoutingEngine::getStop(int id, char* nameOut, int& x, int& y) const
{
    return graph.getStop(id, nameOut, x, y);
}

bool RoutingEngine::getStopAt(int index, int& id, char* nameOut, int& x, int& y) const
{
    return graph.getStopAt(index, id, nameOut, x, y);
}

int RoutingEngine::roadCount() const
{
    return graph.roadCount();
}

bool RoutingEngine::getRoad(int index, int& a, int& b, int& km, bool& closed) const
{
    return graph.getRoad(index, a, b, km, closed);
}

bool RoutingEngine::bruteForceBest(
    int depot,
    const int* stopIds,
    int n,
    Path& out
)
{
    out.len = 0;
    out.distance = 0;
    out.found = false;

    const int MAX_BRUTE_FORCE_STOPS = 8;

    if (stopIds == nullptr || n <= 0 || n > MAX_BRUTE_FORCE_STOPS)
        return false;

    Path depotCheck = shortestPath(depot, depot);

    if (!depotCheck.found)
        return false;

    std::vector<int> order;

    for (int i = 0; i < n; i++)
    {
        if (stopIds[i] == depot)
            return false;

        Path stopCheck = shortestPath(stopIds[i], stopIds[i]);

        if (!stopCheck.found)
            return false;

        for (int j = 0; j < i; j++)
        {
            if (stopIds[i] == stopIds[j])
                return false;
        }

        order.push_back(stopIds[i]);
    }

    std::sort(order.begin(), order.end());

    int bestDistance = INT_MAX;
    std::vector<int> bestOrder;
    bool foundBest = false;

    do
    {
        int currentStop = depot;
        int totalDistance = 0;
        bool validRoute = true;

        for (int i = 0; i < n; i++)
        {
            Path segment = shortestPath(currentStop, order[i]);

            if (!segment.found)
            {
                validRoute = false;
                break;
            }

            if (totalDistance > INT_MAX - segment.distance)
            {
                validRoute = false;
                break;
            }

            totalDistance += segment.distance;
            currentStop = order[i];
        }

        if (validRoute && totalDistance < bestDistance)
        {
            bestDistance = totalDistance;
            bestOrder = order;
            foundBest = true;
        }

    } while (std::next_permutation(order.begin(), order.end()));

    if (!foundBest)
        return false;

    if (!planRoute(depot, bestOrder.data(), n, out))
        return false;

    return true;
}

bool RoutingEngine::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);

    if (!file)
        return false;

    int total = graph.stopCount();

    file << total << '\n';

    for (int i = 0; i < total; i++)
    {
        int id, x, y;
        char name[GRAPH_MAX_NAME];

        if (!graph.getStopAt(i, id, name, x, y))
            return false;

        file << id << ' '
             << std::quoted(name) << ' '
             << x << ' '
             << y << '\n';
    }

    int roads = graph.roadCount();

    file << roads << '\n';

    for (int i = 0; i < roads; i++)
    {
        int a, b, km;
        bool closed;

        if (!graph.getRoad(i, a, b, km, closed))
            return false;

        file << a << ' '
             << b << ' '
             << km << ' '
             << closed << '\n';
    }

    return file.good();
}

bool RoutingEngine::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file)
        return false;

    struct StopData
    {
        int id;
        std::string name;
        int x;
        int y;
    };

    struct RoadData
    {
        int a;
        int b;
        int km;
        bool closed;
    };

    std::vector<StopData> stops;
    std::vector<RoadData> roads;

    int totalStops;

    if (!(file >> totalStops))
        return false;

    if (totalStops < 0 || totalStops > GRAPH_MAX_STOPS)
        return false;

    for (int i = 0; i < totalStops; i++)
    {
        StopData stop;

        if (!(file >> stop.id
                  >> std::quoted(stop.name)
                  >> stop.x
                  >> stop.y))
            return false;

        if (stop.name.empty() || stop.name.length() >= GRAPH_MAX_NAME)
            return false;

        for (const StopData& existing : stops)
        {
            if (existing.id == stop.id)
                return false;
        }

        stops.push_back(stop);
    }

    int totalRoads;

    if (!(file >> totalRoads))
        return false;

    if (totalRoads < 0)
        return false;

    for (int i = 0; i < totalRoads; i++)
    {
        RoadData road;

        if (!(file >> road.a
                  >> road.b
                  >> road.km
                  >> road.closed))
            return false;

        if (road.a == road.b || road.km <= 0)
            return false;

        if (road.closed != 0 && road.closed != 1)
            return false;

        bool foundA = false;
        bool foundB = false;

        for (const StopData& stop : stops)
        {
            if (stop.id == road.a)
                foundA = true;

            if (stop.id == road.b)
                foundB = true;
        }

        if (!foundA || !foundB)
            return false;

        for (const RoadData& existing : roads)
        {
            if ((existing.a == road.a && existing.b == road.b) ||
                (existing.a == road.b && existing.b == road.a))
                return false;
        }

        roads.push_back(road);
    }

    graph.clear();

    for (const StopData& stop : stops)
    {
        if (!graph.addStop(
                stop.id,
                stop.name.c_str(),
                stop.x,
                stop.y))
        {
            graph.clear();
            return false;
        }
    }

    for (const RoadData& road : roads)
    {
        if (!graph.addRoad(road.a, road.b, road.km))
        {
            graph.clear();
            return false;
        }

        if (road.closed)
        {
            if (!graph.closeRoad(road.a, road.b))
            {
                graph.clear();
                return false;
            }
        }
    }

    return true;
}
