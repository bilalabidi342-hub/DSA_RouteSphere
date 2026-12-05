
#include "RoutingEngine.h"

bool RoutingEngine::addStop(
    int id, const char* name, int x, int y
) {
    return graph.addStop(id, name, x, y);
}

bool RoutingEngine::addRoad(
    int a, int b, int km
) {
    return graph.addRoad(a, b, km);
}

bool RoutingEngine::closeRoad(int a, int b) {
    return graph.closeRoad(a, b);
}

bool RoutingEngine::openRoad(int a, int b) {
    return graph.openRoad(a, b);
}

int RoutingEngine::stopCount() const
{
    return graph.stopCount();
}
// Remaining functions will be implemented on later days.
