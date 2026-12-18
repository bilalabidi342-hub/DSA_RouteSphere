#include <cassert>
#include <iostream>
#include <cstdio>

#include "../core/routing/Graph.h"
#include "../core/routing/ArrayQueue.h"
#include "../core/routing/CircularList.h"
#include "../core/routing/RoutingEngine.h"

static void buildProposalDryRunMap(RoutingEngine& re) {
    assert(re.addStop(1, "S", 0, 0));
    assert(re.addStop(2, "A", 2, 0));
    assert(re.addStop(3, "B", 3, 1));
    assert(re.addStop(4, "C", 5, 1));
    assert(re.addStop(5, "D", 8, 2));

    assert(re.addRoad(1, 2, 2)); // S-A 2
    assert(re.addRoad(1, 3, 4)); // S-B 4
    assert(re.addRoad(2, 3, 1)); // A-B 1
    assert(re.addRoad(2, 4, 5)); // A-C 5
    assert(re.addRoad(3, 4, 2)); // B-C 2
    assert(re.addRoad(3, 5, 6)); // B-D 6
    assert(re.addRoad(4, 5, 3)); // C-D 3
}

int main() {
    // 1. ArrayQueue tests
    {
        ArrayQueue q;
        q.enqueue(10);
        q.enqueue(20);
        q.enqueue(30);
        assert(q.dequeue() == 10);
        assert(q.dequeue() == 20);
        assert(q.peek() == 30);
        assert(q.dequeue() == 30);
        assert(q.isEmpty());
    }

    // 2. CircularList tests (repeats daily without reset)
    {
        CircularList cl;
        cl.append(1);
        cl.append(2);
        cl.append(3);
        assert(cl.size() == 3);

        const CircularList::Node* cur = cl.head();
        int expected[6] = {1, 2, 3, 1, 2, 3};
        for (int i = 0; i < 6; i++) {
            assert(cur->stopId == expected[i]);
            cur = cur->next;
        }
    }

    // 3. Proposal Dry Run: Array-based O(V^2) Dijkstra + Greedy Route
    RoutingEngine re;
    buildProposalDryRunMap(re);
    assert(re.stopCount() == 5);
    assert(re.roadCount() == 7);

    // Reject duplicate stop, non-positive stop ID, and non-positive road
    assert(!re.addStop(0, "Zero", 0, 0));
    assert(!re.addStop(-5, "Neg", 0, 0));
    assert(!re.addStop(1, "Dup", 0, 0));
    assert(!re.addRoad(1, 2, 1));
    assert(!re.addRoad(1, 5, 0));

    // Shortest distances from S (1)
    Path pA = re.shortestPath(1, 2);
    Path pB = re.shortestPath(1, 3);
    Path pC = re.shortestPath(1, 4);
    Path pD = re.shortestPath(1, 5);
    assert(pA.found && pA.distance == 2);
    assert(pB.found && pB.distance == 3);
    assert(pC.found && pC.distance == 5);
    assert(pD.found && pD.distance == 8);

    // Nearest stop from S among {B, C, D} is B (3 km)
    int cands[3] = {3, 4, 5};
    assert(re.nearestStop(1, cands, 3) == 3);

    // Greedy route even when stopIds are passed in reverse order D, C, B, A
    int revStops[4] = {5, 4, 3, 2};
    Path greedyPath{};
    CircularList cycle;
    int counts[4] = {1, 1, 1, 1};
    assert(re.planRouteForStudents(1, revStops, counts, 4, greedyPath, &cycle));
    assert(greedyPath.found && greedyPath.distance == 8);
    assert(greedyPath.len == 5);
    assert(greedyPath.stops[0] == 1 && greedyPath.stops[1] == 2 &&
           greedyPath.stops[2] == 3 && greedyPath.stops[3] == 4 &&
           greedyPath.stops[4] == 5);
    assert(cycle.size() == 5);
    assert(RoutingEngine::estimateMinutes(8) == 12);

    // Skip stops with 0 students (skip B=3 and D=5 -> visit A=2 then C=4: S->A->B->C = 2+1+2 = 5 km)
    int partialCounts[4] = {0, 2, 0, 1}; // D=0, C=2, B=0, A=1
    Path skipPath{};
    assert(re.planRouteForStudents(1, revStops, partialCounts, 4, skipPath));
    assert(skipPath.found && skipPath.distance == 5);

    // 4. Road closure B-C (3-4): C becomes 7 via A; all-4-stop tour rises from 8 to 12 (+4 km)
    RerouteReport report{};
    assert(re.closeRoadWithReport(3, 4, 1, revStops, counts, 4, report));
    assert(report.closed && report.rerouted);
    assert(report.oldDistanceKm == 8);
    assert(report.newDistanceKm == 12);
    assert(report.extraDistanceKm == 4);
    assert(report.unreachableCount == 0);
    assert(re.shortestPath(1, 4).distance == 7);

    int acdStops[3] = {2, 4, 5};
    Path acdPath{};
    assert(re.planRoute(1, acdStops, 3, acdPath));
    assert(acdPath.found && acdPath.distance == 10);

    // Reopen B-C restores 8 km
    assert(re.openRoad(3, 4));
    assert(re.shortestPath(1, 4).distance == 5);

    // 5. BFS reachability & removeRoad / removeStop
    {
        RoutingEngine line;
        assert(line.addStop(1, "X", 0, 0));
        assert(line.addStop(2, "Y", 1, 0));
        assert(line.addStop(3, "Z", 2, 0));
        assert(line.addRoad(1, 2, 5));
        assert(line.addRoad(2, 3, 7));

        assert(line.isReachable(1, 3));

        assert(line.closeRoad(2, 3));
        assert(!line.isReachable(1, 3));
        int unreach[MAX_STOPS];
        assert(line.unreachableStopsFrom(1, unreach, MAX_STOPS) == 1 && unreach[0] == 3);

        assert(line.openRoad(2, 3));
        assert(line.removeRoad(2, 3));
        assert(!line.isReachable(1, 3));
        assert(line.roadCount() == 1);

        assert(line.removeStop(2));
        assert(line.stopCount() == 2);
        assert(line.roadCount() == 0);
    }

    // 6. Save & Load map round-trip
    const char* tmpMap = "/tmp/test_routesphere_map.txt";
    assert(re.saveToFile(tmpMap));
    RoutingEngine loaded;
    assert(loaded.loadFromFile(tmpMap));
    assert(loaded.stopCount() == 5 && loaded.roadCount() == 7);
    assert(loaded.shortestPath(1, 5).distance == 8);
    std::remove(tmpMap);

    std::cout << "test_routing PASSED all assertions!\n";
    return 0;
}
