# Complexity Analysis & Benchmark Report — RouteSphere

**Test Environment:** Apple clang++ 17.0.0 (`-std=c++17 -Wall -Wextra`, unoptimized `-O0`), arm64 macOS.  
**Reproduce:** `make build/benchmark_test && ./build/benchmark_test`

---

## 1. Observed Benchmark Results (12/12/2026)

| Benchmark | Workload | Algorithm A | Algorithm B | Speedup |
| --- | --- | --- | --- | --- |
| **Shortest Path (Dijkstra)** | 300 queries on 64-stop sparse map (~123 edges) | **MinHeap Dijkstra:** 3,176 us | **Array-Scan Dijkstra:** 7,851 us | **2.47x faster** |
| **Sorting** | 5,000 reverse-biased integers | **Merge Sort:** 484 us | **Bubble Sort:** 42,357 us | **87.51x faster** |

Both pairs asserted identical outputs (`heapSum == arraySum`, element-by-element equality after sort).

---

## 2. Data Structures & Algorithms Complexity Table

| Module | Structure / Algorithm | Time Complexity (Average / Worst) | Space Complexity | Justification |
| --- | --- | --- | --- | --- |
| M1 | Adjacency List (`Graph::Node`) | Add stop/road: $O(1)$ / $O(\deg)$ | $O(V + E)$ | Road maps are sparse; matrix wastes $O(V^2)$. |
| M1 | Custom `MinHeap` + Dijkstra | $O((V + E)\log V)$ | $O(V)$ | Extract-min & decrease-key in $O(\log V)$ beats $O(V^2)$ scan. |
| M1 | Array Dijkstra (`shortestPathArray`) | $O(V^2)$ | $O(V)$ | Baseline for empirical comparison in `benchmark_test`. |
| M1 | BFS Reachability (`ArrayQueue`) | $O(V + E)$ | $O(V)$ | Unweighted reachability check after road closure. |
| M1 | Tarjan's Bridges (`ArrayStack`) | $O(V + E)$ | $O(V)$ | Single DFS finds all critical roads without edge-removal loop. |
| M1 | Greedy Nearest-Stop Planner | $O(K^2 \cdot (V + E)\log V)$ | $O(V)$ | Fast TSP heuristic for $K$ active stops; skips 0-student stops. |
| M1 | Recursive Brute-Force TSP | $O(K!)$ ($K \le 8$) | $O(K)$ | Measures greedy optimality gap on small maps. |
| M1 | `CircularList` Route | Append $O(1)$, Daily loop $O(1)$/step | $O(K)$ | Repeats daily route automatically without resetting head. |
| M2 | `StudentHashMap` | Insert / Lookup / Delete: $O(1)$ avg / $O(N)$ worst | $O(N)$ | Fast student ID lookup & duplicate rejection. |
| M2 | `LinkedQueue` (Waiting List) | Enqueue / Dequeue: $O(1)$ | $O(W)$ | Fair FIFO promotion when a seat frees or bus is added. |
| M2 | Merge Sort (Students / Buses) | $O(N \log N)$ | $O(N)$ | Predictable $O(N \log N)$ worst-case sorting. |
| M2 | Insertion Sort | $O(N)$ best / $O(N^2)$ worst | $O(1)$ | Efficient for small or nearly-sorted lists. |
| M2 | Binary Search | $O(\log N)$ | $O(1)$ | Fast lookup on merge-sorted student arrays. |
| M2 | `MaxHeap` Top-K Reports | Insert $O(\log N)$, Top-K $O(K \log N)$ | $O(N)$ | Quickly surfaces busiest stops & overloaded buses. |
| M3 | `IntHashMap` & `StringHashMap` | $O(1)$ avg / $O(N)$ worst | $O(N)$ | Rejects duplicate user IDs/usernames and speeds login. |
| M3 | `Trie` Prefix Search | Insert / Search: $O(L + M)$ | $O(\Sigma \cdot \text{nodes})$ | Hash maps cannot answer prefix queries (`"Al*"`). |
| M3 | `UserBST` (In-Order) | Insert/Find $O(h)$, In-order $O(N)$ | $O(N)$ | Yields users in sorted ID order without re-sorting. |
| M3 | `LinkedStack` Undo | Push / Pop: $O(1)$ | $O(U)$ | LIFO undo restores the most recent trip mark. |
| M3 | `TripLog` Doubly Linked List | Append $O(1)$, Browse $\leftrightarrow$: $O(1)$ | $O(T)$ | Bidirectional browsing & $O(1)$ removal without shifting. |
| M3 | Quick Sort (`TripLog` by date) | $O(T \log T)$ avg / $O(T^2)$ worst | $O(\log T)$ | Sorts trip history chronologically by date. |
