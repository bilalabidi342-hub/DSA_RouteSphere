# DSA_RouteSphere

School Bus Route Management System (CS-214-F26) that assigns students to stops and buses, plans shortest routes with Dijkstra + MinHeap, reroutes on road closures (BFS & Tarjan's bridges), tracks daily trips (queue, undo stack, doubly linked log), and provides Trie prefix search, BST user sorting, Merge Sort, Binary Search, and MaxHeap reports — built from scratch without STL containers in core data structures.

## Build & Run

### Using Make (macOS / Linux with `g++`)
```sh
make all
make run_all_tests
./build/console_app
```

### Using `g++` directly (Windows / macOS / Linux)
```sh
g++ -std=c++17 -Wall -Wextra -Icore console/main_console.cpp core/routing/Graph.cpp core/routing/RoutingEngine.cpp -o console_app
./console_app
```

### Using CMake (optional GUI with `-DBUILD_GUI=ON`)
```sh
cmake -B build
cmake --build build
cmake --build build --target run_all_tests
```

Default seeded admin login in `data/users.txt`: username `admin`, password `admin123`.
