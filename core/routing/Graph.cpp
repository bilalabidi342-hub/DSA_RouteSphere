
#include "Graph.h"
#include <iostream>
#include <cstring>
#include <climits>

Graph::Graph() {
    totalStops = 0;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        stops[i].active = false;
        stops[i].head = nullptr;
    }
}

Graph::~Graph() {
    clear();
}

void Graph::clear() {

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

        Node* current = stops[i].head;

        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        stops[i].head = nullptr;
        stops[i].active = false;
    }

    totalStops = 0;
}

int Graph::findStopIndex(int id) const {

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        if (stops[i].active && stops[i].id == id) {
            return i;
        }
    }

    return -1;
}

bool Graph::addStop(int id, const char* name, int x, int y) {

    if (name == nullptr || name[0] == '\0') {
        return false;
    }

    if (std::strlen(name) >= GRAPH_MAX_NAME) {
        return false;
    }

    if (findStopIndex(id) != -1 || totalStops >= GRAPH_MAX_STOPS) {
        return false;
    }

    int index = -1;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        if (!stops[i].active) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        return false;
    }

    stops[index].id = id;
    std::strcpy(stops[index].name, name);
    stops[index].x = x;
    stops[index].y = y;
    stops[index].head = nullptr;
    stops[index].active = true;

    totalStops++;

    return true;
}

bool Graph::addRoad(int a, int b, int km) {

    int indexA = findStopIndex(a);
    int indexB = findStopIndex(b);

    if (indexA == -1 || indexB == -1 || a == b || km <= 0) {
        return false;
    }

    Node* current = stops[indexA].head;

    while (current != nullptr) {
        if (current->stopId == b) {
            return false;
        }

        current = current->next;
    }

    Node* nodeA = new Node;
    nodeA->stopId = b;
    nodeA->distance = km;
    nodeA->closed = false;
    nodeA->next = stops[indexA].head;
    stops[indexA].head = nodeA;

    Node* nodeB = new Node;
    nodeB->stopId = a;
    nodeB->distance = km;
    nodeB->closed = false;
    nodeB->next = stops[indexB].head;
    stops[indexB].head = nodeB;

    return true;
}

bool Graph::closeRoad(int a, int b) {

    int indexA = findStopIndex(a);

    if (indexA == -1 || findStopIndex(b) == -1) {
        return false;
    }

    Node* current = stops[indexA].head;

    while (current != nullptr) {
        if (current->stopId == b) {

            int indexB = findStopIndex(b);
            Node* reverse = stops[indexB].head;

            while (reverse != nullptr) {
                if (reverse->stopId == a) {
                    current->closed = true;
                    reverse->closed = true;
                    return true;
                }

                reverse = reverse->next;
            }
        }

        current = current->next;
    }

    return false;
}

bool Graph::openRoad(int a, int b) {

    int indexA = findStopIndex(a);

    if (indexA == -1 || findStopIndex(b) == -1) {
        return false;
    }

    Node* current = stops[indexA].head;

    while (current != nullptr) {
        if (current->stopId == b) {

            int indexB = findStopIndex(b);
            Node* reverse = stops[indexB].head;

            while (reverse != nullptr) {
                if (reverse->stopId == a) {
                    current->closed = false;
                    reverse->closed = false;
                    return true;
                }

                reverse = reverse->next;
            }
        }

        current = current->next;
    }

    return false;
}

void Graph::printNeighbours(int id) const {

    int index = findStopIndex(id);

    if (index == -1) {
        std::cout << "Stop not found.\n";
        return;
    }

    std::cout << stops[index].name << " -> ";

    Node* current = stops[index].head;

    while (current != nullptr) {

        int neighbourIndex = findStopIndex(current->stopId);

        if (neighbourIndex != -1) {
            std::cout << stops[neighbourIndex].name
                      << "(" << current->distance << " km)";

            if (current->closed) {
                std::cout << "[CLOSED]";
            }

            std::cout << " -> ";
        }

        current = current->next;
    }

    std::cout << "NULL\n";
}

int Graph::stopCount() const {
    return totalStops;
}

bool Graph::getStop(int id, char* nameOut, int& x, int& y) const {

    int index = findStopIndex(id);

    if (index == -1 || nameOut == nullptr) {
        return false;
    }

    std::strcpy(nameOut, stops[index].name);

    x = stops[index].x;
    y = stops[index].y;

    return true;
}

bool Graph::getStopAt(
    int index, int& id, char* nameOut, int& x, int& y
) const {

    if (index < 0 || nameOut == nullptr) {
        return false;
    }

    int currentStop = 0;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

        if (stops[i].active) {

            if (currentStop == index) {
                id = stops[i].id;
                std::strcpy(nameOut, stops[i].name);
                x = stops[i].x;
                y = stops[i].y;

                return true;
            }

            currentStop++;
        }
    }

    return false;
}

int Graph::roadCount() const {

    int count = 0;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

        if (!stops[i].active) {
            continue;
        }

        Node* current = stops[i].head;

        while (current != nullptr) {

            if (stops[i].id < current->stopId) {
                count++;
            }

            current = current->next;
        }
    }

    return count;
}

bool Graph::getRoad(
    int index, int& a, int& b, int& km, bool& closed
) const {

    if (index < 0) {
        return false;
    }

    int currentRoad = 0;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

        if (!stops[i].active) {
            continue;
        }

        Node* current = stops[i].head;

        while (current != nullptr) {

            if (stops[i].id < current->stopId) {

                if (currentRoad == index) {
                    a = stops[i].id;
                    b = current->stopId;
                    km = current->distance;
                    closed = current->closed;

                    return true;
                }

                currentRoad++;
            }

            current = current->next;
        }
    }

    return false;
}

bool Graph::shortestPath(int from, int to, Path& result) const {

    result.len = 0;
    result.distance = 0;
    result.found = false;

    int source = findStopIndex(from);
    int destination = findStopIndex(to);

    if (source == -1 || destination == -1) {
        return false;
    }

    int distances[GRAPH_MAX_STOPS];
    int previous[GRAPH_MAX_STOPS];
    bool visited[GRAPH_MAX_STOPS] = { false };

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        distances[i] = INT_MAX;
        previous[i] = -1;
    }

    distances[source] = 0;

    for (int count = 0; count < totalStops; count++) {

        int current = -1;
        int minimum = INT_MAX;

        for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

            if (stops[i].active &&
                !visited[i] &&
                distances[i] < minimum) {

                minimum = distances[i];
                current = i;
            }
        }

        if (current == -1) {
            break;
        }

        if (current == destination) {
            break;
        }

        visited[current] = true;

        Node* road = stops[current].head;

        while (road != nullptr) {

            if (!road->closed) {

                int neighbour = findStopIndex(road->stopId);

                if (neighbour != -1 && !visited[neighbour]) {

                    if (distances[current] <= INT_MAX - road->distance) {

                        int newDistance =
                            distances[current] + road->distance;

                        if (newDistance < distances[neighbour]) {

                            distances[neighbour] = newDistance;
                            previous[neighbour] = current;
                        }
                    }
                }
            }

            road = road->next;
        }
    }

    if (distances[destination] == INT_MAX) {
        return false;
    }

    int reversedPath[GRAPH_MAX_STOPS];
    int pathLength = 0;

    int current = destination;

    while (current != -1 && pathLength < GRAPH_MAX_STOPS) {

        reversedPath[pathLength] = stops[current].id;
        pathLength++;

        if (current == source) {
            break;
        }

        current = previous[current];
    }

    if (pathLength == 0 ||
        reversedPath[pathLength - 1] != from) {
        return false;
    }

    for (int i = 0; i < pathLength; i++) {
        result.stops[i] = reversedPath[pathLength - 1 - i];
    }

    result.len = pathLength;
    result.distance = distances[destination];
    result.found = true;

    return true;
}

int Graph::criticalRoads(int outA[], int outB[]) const {

    if (outA == nullptr || outB == nullptr) {
        return 0;
    }

    int criticalCount = 0;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

        if (!stops[i].active) {
            continue;
        }

        Node* road = stops[i].head;

        while (road != nullptr) {

            int a = stops[i].id;
            int b = road->stopId;

            if (a < b && !road->closed) {

                int start = findStopIndex(a);
                int destination = findStopIndex(b);

                bool visited[GRAPH_MAX_STOPS] = { false };
                int stack[GRAPH_MAX_STOPS];
                int top = 0;

                stack[top++] = start;
                visited[start] = true;

                while (top > 0) {

                    int current = stack[--top];

                    Node* neighbour = stops[current].head;

                    while (neighbour != nullptr) {

                        int nextIndex = findStopIndex(neighbour->stopId);

                        bool sameRoad =
                            (stops[current].id == a &&
                             neighbour->stopId == b) ||
                            (stops[current].id == b &&
                             neighbour->stopId == a);

                        if (!neighbour->closed &&
                            !sameRoad &&
                            nextIndex != -1 &&
                            !visited[nextIndex]) {

                            visited[nextIndex] = true;
                            stack[top++] = nextIndex;
                        }

                        neighbour = neighbour->next;
                    }
                }

                if (!visited[destination]) {

                    outA[criticalCount] = a;
                    outB[criticalCount] = b;
                    criticalCount++;
                }
            }

            road = road->next;
        }
    }

    return criticalCount;
}
