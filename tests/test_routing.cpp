
#include <iostream>

#include "../core/routing/Graph.h"
#include "../core/routing/ArrayQueue.h"
#include "../core/routing/ArrayStack.h"

using namespace std;

int main() {

    cout << "===== GRAPH TEST =====\n\n";

    Graph graph;

    // Adding five stops
    graph.addStop(1, "S", 0, 0);
    graph.addStop(2, "A", 1, 0);
    graph.addStop(3, "B", 2, 0);
    graph.addStop(4, "C", 3, 0);
    graph.addStop(5, "D", 4, 0);

    // Adding seven roads
    graph.addRoad(1, 2, 2);
    graph.addRoad(1, 3, 4);
    graph.addRoad(2, 3, 1);
    graph.addRoad(2, 4, 5);
    graph.addRoad(3, 4, 2);
    graph.addRoad(3, 5, 6);
    graph.addRoad(4, 5, 3);

    cout << "Total Stops: " << graph.stopCount() << "\n\n";

    cout << "Neighbours:\n";

    graph.printNeighbours(1);
    graph.printNeighbours(2);
    graph.printNeighbours(3);
    graph.printNeighbours(4);
    graph.printNeighbours(5);

    cout << "\n===== QUEUE TEST =====\n";

    ArrayQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << "Removed: " << q.dequeue() << endl;
    cout << "Removed: " << q.dequeue() << endl;

    cout << "\n===== STACK TEST =====\n";

    ArrayStack s;

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Removed: " << s.pop() << endl;
    cout << "Removed: " << s.pop() << endl;

    return 0;
}
