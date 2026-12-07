
#ifndef ROUTING_ENGINE_H
#define ROUTING_ENGINE_H

#include "../common.h"
#include "Graph.h"
#include <string>

class RoutingEngine {

private:

    Graph graph;

public:

    bool addStop(int id, const char* name, int x, int y);

    bool addRoad(int a, int b, int km);

    bool closeRoad(int a, int b);

    bool openRoad(int a, int b);

    Path shortestPath(int from, int to);

    int nearestStop(int fromStop, const int* candidates, int n);

    bool planRoute(int depot, const int* stopIds, int n, Path& out);

    bool isReachable(int a, int b);

    int criticalRoads(int outA[], int outB[]);

    int stopCount() const;

    bool getStop(int id, char* nameOut, int& x, int& y) const;

    bool getStopAt(int index, int& id, char* nameOut, int& x, int& y) const;

    int roadCount() const;

    bool getRoad(int index, int& a, int& b, int& km, bool& closed) const;

    bool bruteForceBest(int depot, const int* stopIds, int n, Path& out);

    bool saveToFile(const std::string& filename);

    bool loadFromFile(const std::string& filename);
};

#endif
