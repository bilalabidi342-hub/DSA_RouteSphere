#include <cassert>
#include <chrono>
#include <iostream>

#include "../core/fleet/sorting.h"

int main() {
    const int sizes[5] = {500, 1000, 2500, 5000, 10000};
    std::cout << "===== MERGE SORT vs BUBBLE SORT BENCHMARK =====\n";
    std::cout << "N\tMergeSort(us)\tBubbleSort(us)\n";

    long long lastMerge = 0, lastBubble = 0;

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        int* arrMerge = new int[n];
        int* arrBubble = new int[n];
        for (int i = 0; i < n; i++) {
            int val = (n - i) * 3 + (i % 7);
            arrMerge[i] = val;
            arrBubble[i] = val;
        }

        auto s1 = std::chrono::steady_clock::now();
        FleetSorting::mergeSortIntArray(arrMerge, n);
        auto s2 = std::chrono::steady_clock::now();

        auto s3 = std::chrono::steady_clock::now();
        FleetSorting::bubbleSortIntArray(arrBubble, n);
        auto s4 = std::chrono::steady_clock::now();

        for (int i = 0; i < n; i++) {
            assert(arrMerge[i] == arrBubble[i]);
            if (i > 0) {
                assert(arrMerge[i - 1] <= arrMerge[i]);
            }
        }

        long long mergeUs = std::chrono::duration_cast<std::chrono::microseconds>(s2 - s1).count();
        long long bubbleUs = std::chrono::duration_cast<std::chrono::microseconds>(s4 - s3).count();
        std::cout << n << "\t" << mergeUs << "\t\t" << bubbleUs << "\n";

        lastMerge = mergeUs;
        lastBubble = bubbleUs;

        delete[] arrMerge;
        delete[] arrBubble;
    }

    assert(lastMerge < lastBubble);
    std::cout << "benchmark_test PASSED all assertions!\n";
    return 0;
}
