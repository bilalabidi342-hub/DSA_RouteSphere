#include "RoutingEngine.h"

#include <fstream>
#include <iomanip>
#include <cstring>
#include <climits>

bool RoutingEngine::addStop(int id, const char* name, int x, int y) {
    return graph.addStop(id, name, x, y);
}

bool RoutingEngine::removeStop(int id) {
    return graph.removeStop(id);
}

bool RoutingEngine::addRoad(int a, int b, int km) {
    return graph.addRoad(a, b, km);
}

bool RoutingEngine::removeRoad(int a, int b) {
    return graph.removeRoad(a, b);
}

bool RoutingEngine::closeRoad(int a, int b) {
    return graph.closeRoad(a, b);
}

bool RoutingEngine::openRoad(int a, int b) {
    return graph.openRoad(a, b);
}

Path RoutingEngine::shortestPath(int from, int to) {
    Path result{};
    graph.shortestPath(from, to, result);
    return result;
}

bool RoutingEngine::isReachable(int a, int b) {
    return graph.isReachableBFS(a, b);
}

int RoutingEngine::unreachableStopsFrom(int from, int outStopIds[], int maxOut) const {
    return graph.unreachableStopsFrom(from, outStopIds, maxOut);
}

int RoutingEngine::nearestStop(int fromStop, const int* candidates, int n) {
    if (n <= 0 || candidates == nullptr) {
        return -1;
    }

    int nearest = -1;
    int shortestDistance = -1;

    for (int i = 0; i < n; i++) {
        Path result = shortestPath(fromStop, candidates[i]);
        if (result.found) {
            if (nearest == -1 || result.distance < shortestDistance) {
                nearest = candidates[i];
                shortestDistance = result.distance;
            }
        }
    }

    return nearest;
}

bool RoutingEngine::planRouteInOrder(
    int depot,
    const int* stopIds,
    int n,
    Path& out
) {
    out.len = 0;
    out.distance = 0;
    out.found = false;

    if (n < 0 || n >= MAX_STOPS || (n > 0 && stopIds == nullptr)) {
        return false;
    }

    Path first = shortestPath(depot, depot);
    if (!first.found) {
        return false;
    }

    out.stops[0] = depot;
    out.len = 1;

    int currentStop = depot;

    for (int i = 0; i < n; i++) {
        Path segment = shortestPath(currentStop, stopIds[i]);
        if (!segment.found) {
            out.len = 0;
            out.distance = 0;
            return false;
        }
        if (out.distance > INT_MAX - segment.distance) {
            out.len = 0;
            out.distance = 0;
            return false;
        }

        for (int j = 1; j < segment.len; j++) {
            if (out.len >= MAX_STOPS) {
                out.len = 0;
                out.distance = 0;
                return false;
            }
            out.stops[out.len++] = segment.stops[j];
        }

        out.distance += segment.distance;
        currentStop = stopIds[i];
    }

    out.found = true;
    return true;
}

bool RoutingEngine::planRoute(int depot, const int* stopIds, int n, Path& out) {
    int counts[MAX_STOPS];
    if (n < 0 || n >= MAX_STOPS) {
        out.len = 0;
        out.distance = 0;
        out.found = false;
        return false;
    }
    for (int i = 0; i < n; i++) {
        counts[i] = 1;
    }
    return planRouteForStudents(depot, stopIds, counts, n, out, nullptr);
}

bool RoutingEngine::planRouteForStudents(
    int depot,
    const int* stopIds,
    const int* studentCounts,
    int n,
    Path& out,
    CircularList* outCycle
) {
    out.len = 0;
    out.distance = 0;
    out.found = false;
    if (outCycle != nullptr) {
        outCycle->clear();
    }

    if (n < 0 || n >= MAX_STOPS || (n > 0 && stopIds == nullptr)) {
        return false;
    }

    if (!graph.hasStop(depot)) {
        return false;
    }

    // Collect unique active target stops that have at least 1 student
    int targets[MAX_STOPS];
    bool visited[MAX_STOPS];
    int targetCount = 0;

    for (int i = 0; i < n; i++) {
        int count = (studentCounts == nullptr) ? 1 : studentCounts[i];
        if (count <= 0) {
            continue;
        }
        int sid = stopIds[i];
        if (sid == depot) {
            continue;
        }
        if (!graph.hasStop(sid)) {
            return false;
        }
        bool dup = false;
        for (int j = 0; j < targetCount; j++) {
            if (targets[j] == sid) {
                dup = true;
                break;
            }
        }
        if (!dup) {
            targets[targetCount] = sid;
            visited[targetCount] = false;
            targetCount++;
        }
    }

    out.stops[0] = depot;
    out.len = 1;
    if (outCycle != nullptr) {
        outCycle->append(depot);
    }

    int currentStop = depot;

    for (int step = 0; step < targetCount; step++) {
        int bestIdx = -1;
        Path bestSeg{};

        for (int i = 0; i < targetCount; i++) {
            if (visited[i]) {
                continue;
            }
            Path seg = shortestPath(currentStop, targets[i]);
            if (seg.found) {
                if (bestIdx == -1 || seg.distance < bestSeg.distance) {
                    bestIdx = i;
                    bestSeg = seg;
                }
            }
        }

        if (bestIdx == -1) {
            out.len = 0;
            out.distance = 0;
            if (outCycle != nullptr) {
                outCycle->clear();
            }
            return false;
        }

        if (out.distance > INT_MAX - bestSeg.distance) {
            out.len = 0;
            out.distance = 0;
            if (outCycle != nullptr) {
                outCycle->clear();
            }
            return false;
        }

        for (int j = 1; j < bestSeg.len; j++) {
            if (out.len >= MAX_STOPS) {
                out.len = 0;
                out.distance = 0;
                if (outCycle != nullptr) {
                    outCycle->clear();
                }
                return false;
            }
            out.stops[out.len++] = bestSeg.stops[j];
            if (outCycle != nullptr) {
                outCycle->append(bestSeg.stops[j]);
            }
        }

        out.distance += bestSeg.distance;
        currentStop = targets[bestIdx];
        visited[bestIdx] = true;
    }

    out.found = true;
    return true;
}

bool RoutingEngine::closeRoadWithReport(
    int a,
    int b,
    int depot,
    const int* stopIds,
    const int* studentCounts,
    int n,
    RerouteReport& report
) {
    report.closed = false;
    report.rerouted = false;
    report.oldDistanceKm = 0;
    report.newDistanceKm = 0;
    report.extraDistanceKm = 0;
    report.unreachableCount = 0;
    report.newRoute = Path{};

    Path oldRoute{};
    bool hadOld = planRouteForStudents(depot, stopIds, studentCounts, n, oldRoute, nullptr);
    if (hadOld) {
        report.oldDistanceKm = oldRoute.distance;
    }

    if (!closeRoad(a, b)) {
        return false;
    }
    report.closed = true;

    report.unreachableCount = unreachableStopsFrom(depot, report.unreachableStops, MAX_STOPS);

    if (planRouteForStudents(depot, stopIds, studentCounts, n, report.newRoute, nullptr)) {
        report.rerouted = true;
        report.newDistanceKm = report.newRoute.distance;
        report.extraDistanceKm = hadOld ? (report.newDistanceKm - report.oldDistanceKm) : 0;
    }

    return true;
}

double RoutingEngine::estimateHours(int distanceKm) {
    if (distanceKm <= 0) {
        return 0.0;
    }
    return static_cast<double>(distanceKm) / static_cast<double>(AVG_SPEED_KMH);
}

int RoutingEngine::estimateMinutes(int distanceKm) {
    if (distanceKm <= 0) {
        return 0;
    }
    return (distanceKm * 60 + AVG_SPEED_KMH / 2) / AVG_SPEED_KMH;
}

int RoutingEngine::stopCount() const {
    return graph.stopCount();
}

bool RoutingEngine::hasStop(int id) const {
    return graph.hasStop(id);
}

bool RoutingEngine::getStop(int id, char* nameOut, int& x, int& y) const {
    return graph.getStop(id, nameOut, x, y);
}

bool RoutingEngine::getStopAt(int index, int& id, char* nameOut, int& x, int& y) const {
    return graph.getStopAt(index, id, nameOut, x, y);
}

int RoutingEngine::getNeighbours(int id, int outStopIds[], int outDist[], bool outClosed[], int maxOut) const {
    return graph.getNeighbours(id, outStopIds, outDist, outClosed, maxOut);
}

int RoutingEngine::roadCount() const {
    return graph.roadCount();
}

bool RoutingEngine::getRoad(int index, int& a, int& b, int& km, bool& closed) const {
    return graph.getRoad(index, a, b, km, closed);
}

bool RoutingEngine::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        return false;
    }

    int total = graph.stopCount();
    file << total << '\n';

    for (int i = 0; i < total; i++) {
        int id, x, y;
        char name[GRAPH_MAX_NAME];
        if (!graph.getStopAt(i, id, name, x, y)) {
            return false;
        }
        file << id << ' ' << std::quoted(name) << ' ' << x << ' ' << y << '\n';
    }

    int roads = graph.roadCount();
    file << roads << '\n';

    for (int i = 0; i < roads; i++) {
        int a, b, km;
        bool closed;
        if (!graph.getRoad(i, a, b, km, closed)) {
            return false;
        }
        file << a << ' ' << b << ' ' << km << ' ' << closed << '\n';
    }

    return file.good();
}

bool RoutingEngine::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    struct StopData {
        int id;
        char name[GRAPH_MAX_NAME];
        int x;
        int y;
    };

    struct RoadData {
        int a;
        int b;
        int km;
        bool closed;
    };

    const int MAX_ROADS = 512;
    StopData stops[GRAPH_MAX_STOPS];
    RoadData roads[MAX_ROADS];

    int totalStops = 0;
    if (!(file >> totalStops)) {
        return false;
    }
    if (totalStops < 0 || totalStops > GRAPH_MAX_STOPS) {
        return false;
    }

    for (int i = 0; i < totalStops; i++) {
        std::string tmpName;
        if (!(file >> stops[i].id >> std::quoted(tmpName) >> stops[i].x >> stops[i].y)) {
            return false;
        }
        if (tmpName.empty() || tmpName.length() >= GRAPH_MAX_NAME) {
            return false;
        }
        std::strcpy(stops[i].name, tmpName.c_str());

        for (int j = 0; j < i; j++) {
            if (stops[j].id == stops[i].id) {
                return false;
            }
        }
    }

    int totalRoads = 0;
    if (!(file >> totalRoads)) {
        return false;
    }
    if (totalRoads < 0 || totalRoads > MAX_ROADS) {
        return false;
    }

    for (int i = 0; i < totalRoads; i++) {
        int closedInt = 0;
        if (!(file >> roads[i].a >> roads[i].b >> roads[i].km >> closedInt)) {
            return false;
        }
        if (roads[i].a == roads[i].b || roads[i].km <= 0) {
            return false;
        }
        if (closedInt != 0 && closedInt != 1) {
            return false;
        }
        roads[i].closed = (closedInt == 1);

        bool foundA = false;
        bool foundB = false;
        for (int j = 0; j < totalStops; j++) {
            if (stops[j].id == roads[i].a) foundA = true;
            if (stops[j].id == roads[i].b) foundB = true;
        }
        if (!foundA || !foundB) {
            return false;
        }

        for (int j = 0; j < i; j++) {
            if ((roads[j].a == roads[i].a && roads[j].b == roads[i].b) ||
                (roads[j].a == roads[i].b && roads[j].b == roads[i].a)) {
                return false;
            }
        }
    }

    std::string extraToken;
    if (file >> extraToken) {
        return false;
    }

    graph.clear();

    for (int i = 0; i < totalStops; i++) {
        if (!graph.addStop(stops[i].id, stops[i].name, stops[i].x, stops[i].y)) {
            graph.clear();
            return false;
        }
    }

    for (int i = 0; i < totalRoads; i++) {
        if (!graph.addRoad(roads[i].a, roads[i].b, roads[i].km)) {
            graph.clear();
            return false;
        }
        if (roads[i].closed) {
            if (!graph.closeRoad(roads[i].a, roads[i].b)) {
                graph.clear();
                return false;
            }
        }
    }

    return true;
}
