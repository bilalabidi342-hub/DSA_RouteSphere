#include "Graph.h"
#include "ArrayQueue.h"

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

bool Graph::hasStop(int id) const {
    return findStopIndex(id) != -1;
}

bool Graph::removeDirectedEdge(int fromIdx, int targetStopId) {
    if (fromIdx < 0 || fromIdx >= GRAPH_MAX_STOPS || !stops[fromIdx].active) {
        return false;
    }

    Node* prev = nullptr;
    Node* curr = stops[fromIdx].head;

    while (curr != nullptr) {
        if (curr->stopId == targetStopId) {
            if (prev == nullptr) {
                stops[fromIdx].head = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

bool Graph::addStop(int id, const char* name, int x, int y) {
    if (id <= 0 || name == nullptr || name[0] == '\0') {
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

bool Graph::removeStop(int id) {
    int index = findStopIndex(id);
    if (index == -1) {
        return false;
    }

    // Remove all outgoing edges from this stop
    Node* curr = stops[index].head;
    while (curr != nullptr) {
        Node* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    stops[index].head = nullptr;

    // Remove all incoming edges from every other active stop
    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        if (i != index && stops[i].active) {
            removeDirectedEdge(i, id);
        }
    }

    stops[index].active = false;
    totalStops--;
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

bool Graph::removeRoad(int a, int b) {
    int indexA = findStopIndex(a);
    int indexB = findStopIndex(b);

    if (indexA == -1 || indexB == -1) {
        return false;
    }

    bool removedAB = removeDirectedEdge(indexA, b);
    bool removedBA = removeDirectedEdge(indexB, a);

    return removedAB && removedBA;
}

bool Graph::closeRoad(int a, int b) {
    int indexA = findStopIndex(a);
    int indexB = findStopIndex(b);

    if (indexA == -1 || indexB == -1) {
        return false;
    }

    Node* current = stops[indexA].head;
    while (current != nullptr) {
        if (current->stopId == b) {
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
    int indexB = findStopIndex(b);

    if (indexA == -1 || indexB == -1) {
        return false;
    }

    Node* current = stops[indexA].head;
    while (current != nullptr) {
        if (current->stopId == b) {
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

int Graph::getNeighbours(int id, int outStopIds[], int outDist[], bool outClosed[], int maxOut) const {
    int index = findStopIndex(id);
    if (index == -1 || maxOut <= 0) {
        return 0;
    }

    int count = 0;
    Node* current = stops[index].head;
    while (current != nullptr && count < maxOut) {
        if (outStopIds) outStopIds[count] = current->stopId;
        if (outDist)    outDist[count] = current->distance;
        if (outClosed)  outClosed[count] = current->closed;
        count++;
        current = current->next;
    }
    return count;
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

bool Graph::getStopAt(int index, int& id, char* nameOut, int& x, int& y) const {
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

bool Graph::getRoad(int index, int& a, int& b, int& km, bool& closed) const {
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

static bool reconstructPath(
    const int stopsIds[],
    const int previous[],
    int source,
    int destination,
    int from,
    int dist,
    Path& result
) {
    if (dist == INT_MAX) {
        return false;
    }

    int reversedPath[GRAPH_MAX_STOPS];
    int pathLength = 0;
    int current = destination;

    while (current != -1 && pathLength < GRAPH_MAX_STOPS) {
        reversedPath[pathLength++] = stopsIds[current];
        if (current == source) {
            break;
        }
        current = previous[current];
    }

    if (pathLength == 0 || reversedPath[pathLength - 1] != from) {
        return false;
    }

    for (int i = 0; i < pathLength; i++) {
        result.stops[i] = reversedPath[pathLength - 1 - i];
    }

    result.len = pathLength;
    result.distance = dist;
    result.found = true;
    return true;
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
    int stopIds[GRAPH_MAX_STOPS];
    bool visited[GRAPH_MAX_STOPS] = { false };

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        distances[i] = INT_MAX;
        previous[i] = -1;
        stopIds[i] = stops[i].active ? stops[i].id : -1;
    }

    distances[source] = 0;

    for (int count = 0; count < totalStops; count++) {
        int current = -1;
        int minimum = INT_MAX;

        for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
            if (stops[i].active && !visited[i] && distances[i] < minimum) {
                minimum = distances[i];
                current = i;
            }
        }

        if (current == -1 || current == destination) {
            break;
        }

        visited[current] = true;

        Node* road = stops[current].head;
        while (road != nullptr) {
            if (!road->closed) {
                int neighbour = findStopIndex(road->stopId);
                if (neighbour != -1 && !visited[neighbour]) {
                    if (distances[current] <= INT_MAX - road->distance) {
                        int newDistance = distances[current] + road->distance;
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

    return reconstructPath(stopIds, previous, source, destination, from, distances[destination], result);
}

bool Graph::isReachableBFS(int from, int to) const {
    int source = findStopIndex(from);
    int destination = findStopIndex(to);
    if (source == -1 || destination == -1) {
        return false;
    }
    if (source == destination) {
        return true;
    }

    bool visited[GRAPH_MAX_STOPS] = { false };
    ArrayQueue q;

    visited[source] = true;
    q.enqueue(source);

    while (!q.isEmpty()) {
        int current = q.dequeue();
        if (current == destination) {
            return true;
        }

        Node* road = stops[current].head;
        while (road != nullptr) {
            if (!road->closed) {
                int nextIdx = findStopIndex(road->stopId);
                if (nextIdx != -1 && !visited[nextIdx]) {
                    visited[nextIdx] = true;
                    q.enqueue(nextIdx);
                }
            }
            road = road->next;
        }
    }

    return false;
}

int Graph::unreachableStopsFrom(int from, int outStopIds[], int maxOut) const {
    int source = findStopIndex(from);
    if (source == -1 || maxOut <= 0) {
        return 0;
    }

    bool visited[GRAPH_MAX_STOPS] = { false };
    ArrayQueue q;

    visited[source] = true;
    q.enqueue(source);

    while (!q.isEmpty()) {
        int current = q.dequeue();
        Node* road = stops[current].head;
        while (road != nullptr) {
            if (!road->closed) {
                int nextIdx = findStopIndex(road->stopId);
                if (nextIdx != -1 && !visited[nextIdx]) {
                    visited[nextIdx] = true;
                    q.enqueue(nextIdx);
                }
            }
            road = road->next;
        }
    }

    int count = 0;
    for (int i = 0; i < GRAPH_MAX_STOPS && count < maxOut; i++) {
        if (stops[i].active && !visited[i]) {
            if (outStopIds != nullptr) {
                outStopIds[count] = stops[i].id;
            }
            count++;
        }
    }
    return count;
}
