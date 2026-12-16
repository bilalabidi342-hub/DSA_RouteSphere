#ifndef ROUTING_ENGINE_H
#define ROUTING_ENGINE_H

#include "../common.h"
#include "Graph.h"
#include "CircularList.h"
#include <string>

struct RerouteReport {
    bool closed;
    bool rerouted;
    int oldDistanceKm;
    int newDistanceKm;
    int extraDistanceKm;
    int unreachableCount;
    int unreachableStops[MAX_STOPS];
    Path newRoute;
};

class RoutingEngine {
private:
    Graph graph;

public:
    bool addStop(int id, const char* name, int x, int y);
    bool removeStop(int id);
    bool addRoad(int a, int b, int km);
    bool removeRoad(int a, int b);
    bool closeRoad(int a, int b);
    bool openRoad(int a, int b);

    bool closeRoadWithReport(
        int a,
        int b,
        int depot,
        const int* stopIds,
        const int* studentCounts,
        int n,
        RerouteReport& report
    );

    Path shortestPath(int from, int to);

    int nearestStop(int fromStop, const int* candidates, int n);

    // Greedy nearest-stop route planner (Req 4.2)
    bool planRoute(int depot, const int* stopIds, int n, Path& out);

    // Greedy nearest-stop skipping stops with studentCounts[i] <= 0 (Req 4.2, 4.3, 4.5)
    bool planRouteForStudents(
        int depot,
        const int* stopIds,
        const int* studentCounts,
        int n,
        Path& out,
        CircularList* outCycle = nullptr
    );

    // Visits stops strictly in caller-supplied order
    bool planRouteInOrder(int depot, const int* stopIds, int n, Path& out);

    static double estimateHours(int distanceKm);
    static int estimateMinutes(int distanceKm);

    bool isReachable(int a, int b);
    int unreachableStopsFrom(int from, int outStopIds[], int maxOut) const;

    int stopCount() const;
    bool hasStop(int id) const;
    bool getStop(int id, char* nameOut, int& x, int& y) const;
    bool getStopAt(int index, int& id, char* nameOut, int& x, int& y) const;
    int getNeighbours(int id, int outStopIds[], int outDist[], bool outClosed[], int maxOut) const;

    int roadCount() const;
    bool getRoad(int index, int& a, int& b, int& km, bool& closed) const;

    bool saveToFile(const std::string& filename);
    bool loadFromFile(const std::string& filename);
};

#endif
