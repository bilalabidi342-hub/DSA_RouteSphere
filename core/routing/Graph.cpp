
#include "Graph.h"
#include <iostream>
#include <cstring>

Graph::Graph() {
    totalStops = 0;

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {
        stops[i].active = false;
        stops[i].head = nullptr;
    }
}

Graph::~Graph() {

    for (int i = 0; i < GRAPH_MAX_STOPS; i++) {

        Node* current = stops[i].head;

        while (current != nullptr) {

            Node* temp = current;
            current = current->next;

            delete temp;
        }
    }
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

    if (findStopIndex(id) != -1) {
        return false;
    }

    if (totalStops >= GRAPH_MAX_STOPS) {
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

    if (indexA == -1 || indexB == -1) {
        return false;
    }

    if (a == b || km <= 0) {
        return false;
    }

    // Prevent duplicate roads.
    Node* current = stops[indexA].head;

    while (current != nullptr) {

        if (current->stopId == b) {
            return false;
        }

        current = current->next;
    }

    // Create A -> B.
    Node* nodeA = new Node;

    nodeA->stopId = b;
    nodeA->distance = km;
    nodeA->closed = false;

    nodeA->next = stops[indexA].head;
    stops[indexA].head = nodeA;

    // Create B -> A.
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

        std::cout << stops[neighbourIndex].name
                  << "(" << current->distance << " km)";

        if (current->closed) {
            std::cout << "[CLOSED]";
        }

        std::cout << " -> ";

        current = current->next;
    }

    std::cout << "NULL\n";
}

int Graph::stopCount() const {
    return totalStops;
}
