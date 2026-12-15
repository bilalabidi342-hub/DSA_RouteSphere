#ifndef GRAPH_H
#define GRAPH_H

#include "../common.h"

const int GRAPH_MAX_STOPS = MAX_STOPS;
const int GRAPH_MAX_NAME  = MAX_NAME;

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
    bool removeDirectedEdge(int fromIdx, int targetStopId);

public:
    Graph();
    ~Graph();

    void clear();

    bool addStop(int id, const char* name, int x, int y);
    bool removeStop(int id);
    bool addRoad(int a, int b, int km);
    bool removeRoad(int a, int b);
    bool closeRoad(int a, int b);
    bool openRoad(int a, int b);

    int getNeighbours(int id, int outStopIds[], int outDist[], bool outClosed[], int maxOut) const;

    int stopCount() const;
    bool hasStop(int id) const;

    bool getStop(int id, char* nameOut, int& x, int& y) const;
    bool getStopAt(int index, int& id, char* nameOut, int& x, int& y) const;

    int roadCount() const;
    bool getRoad(int index, int& a, int& b, int& km, bool& closed) const;

    // Array-based O(V^2) Dijkstra
    bool shortestPath(int from, int to, Path& result) const;

    // BFS reachability using ArrayQueue
    bool isReachableBFS(int from, int to) const;
    int unreachableStopsFrom(int from, int outStopIds[], int maxOut) const;
};

#endif
