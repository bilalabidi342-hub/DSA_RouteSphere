
#ifndef GRAPH_H
#define GRAPH_H

#include "../common.h"

const int GRAPH_MAX_STOPS = 64;
const int GRAPH_MAX_NAME = 32;

class Graph {

private:

    struct Node {
        int stopId;
        int distance;
        bool closed;
        Node* next;
    };

    struct Stop {
        int id;
        char name[GRAPH_MAX_NAME];
        int x;
        int y;
        bool active;
        Node* head;
    };

    Stop stops[GRAPH_MAX_STOPS];
    int totalStops;

    int findStopIndex(int id) const;

public:

    Graph();
    ~Graph();

    void clear();

    bool addStop(int id, const char* name, int x, int y);
    bool addRoad(int a, int b, int km);
    bool closeRoad(int a, int b);
    bool openRoad(int a, int b);

    void printNeighbours(int id) const;

    int stopCount() const;

    bool getStop(int id, char* nameOut, int& x, int& y) const;

    bool getStopAt(int index, int& id, char* nameOut, int& x, int& y) const;

    int roadCount() const;

    bool getRoad(int index, int& a, int& b, int& km, bool& closed) const;

    bool shortestPath(int from, int to, Path& result) const;

    int criticalRoads(int outA[], int outB[]) const;
};

#endif
