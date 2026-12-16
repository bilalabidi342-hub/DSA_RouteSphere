#ifndef REPORT_MANAGER_H
#define REPORT_MANAGER_H

#include "bus_manager.h"
#include "../students/student_manager.h"
#include "../routing/RoutingEngine.h"
#include <cstring>

struct ReportRecord {
    int id;
    char label[MAX_NAME];
    int value;
    int extra;
};

class ReportManager {
private:
    static bool higherPriority(const ReportRecord& a, const ReportRecord& b) {
        if (a.value != b.value) {
            return a.value > b.value;
        }
        if (a.extra != b.extra) {
            return a.extra > b.extra;
        }
        return a.id < b.id;
    }

    static void mergeRecords(ReportRecord arr[], ReportRecord tmp[], int left, int mid, int right) {
        int i = left;
        int j = mid + 1;
        int k = left;
        while (i <= mid && j <= right) {
            if (higherPriority(arr[i], arr[j])) {
                tmp[k++] = arr[i++];
            } else {
                tmp[k++] = arr[j++];
            }
        }
        while (i <= mid) tmp[k++] = arr[i++];
        while (j <= right) tmp[k++] = arr[j++];
        for (int p = left; p <= right; p++) {
            arr[p] = tmp[p];
        }
    }

    static void mergeSortRec(ReportRecord arr[], ReportRecord tmp[], int left, int right) {
        if (left >= right) {
            return;
        }
        int mid = left + (right - left) / 2;
        mergeSortRec(arr, tmp, left, mid);
        mergeSortRec(arr, tmp, mid + 1, right);
        mergeRecords(arr, tmp, left, mid, right);
    }

    static void mergeSortDescending(ReportRecord arr[], int n) {
        if (n <= 1) {
            return;
        }
        ReportRecord* tmp = new ReportRecord[n];
        mergeSortRec(arr, tmp, 0, n - 1);
        delete[] tmp;
    }

public:
    // Merge-sorts stops by student load (descending), then returns the first K.
    static int topKBusiestStops(
        const RoutingEngine& routing,
        const StudentManager& students,
        int k,
        ReportRecord out[],
        int maxOut
    ) {
        if (k <= 0 || out == nullptr || maxOut <= 0) {
            return 0;
        }
        ReportRecord records[MAX_STOPS];
        int count = 0;
        int totalStops = routing.stopCount();
        for (int i = 0; i < totalStops && count < MAX_STOPS; i++) {
            int id = 0, x = 0, y = 0;
            char name[MAX_NAME];
            if (routing.getStopAt(i, id, name, x, y)) {
                records[count].id = id;
                std::strncpy(records[count].label, name, MAX_NAME - 1);
                records[count].label[MAX_NAME - 1] = '\0';
                records[count].value = students.studentsAtStop(id);
                records[count].extra = 0;
                count++;
            }
        }

        mergeSortDescending(records, count);

        int limit = count < k ? count : k;
        if (limit > maxOut) limit = maxOut;
        for (int i = 0; i < limit; i++) {
            out[i] = records[i];
        }
        return limit;
    }

    // Merge-sorts buses by load % descending (tie-broken by occupied seats), then returns the first K.
    static int topKOverloadedBuses(
        const BusManager& buses,
        int k,
        ReportRecord out[],
        int maxOut
    ) {
        if (k <= 0 || out == nullptr || maxOut <= 0) {
            return 0;
        }
        ReportRecord records[MAX_BUSES];
        int count = 0;
        int total = buses.getTotalBuses();
        for (int i = 0; i < total && count < MAX_BUSES; i++) {
            const Bus* b = buses.getBusAt(i);
            if (b != nullptr) {
                records[count].id = b->getId();
                std::strncpy(records[count].label, b->getRegistrationNumber(), MAX_NAME - 1);
                records[count].label[MAX_NAME - 1] = '\0';
                records[count].value = b->getLoadPercent();
                records[count].extra = b->getOccupied();
                count++;
            }
        }

        mergeSortDescending(records, count);

        int limit = count < k ? count : k;
        if (limit > maxOut) limit = maxOut;
        for (int i = 0; i < limit; i++) {
            out[i] = records[i];
        }
        return limit;
    }
};

#endif
