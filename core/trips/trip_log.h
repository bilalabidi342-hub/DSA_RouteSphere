#ifndef TRIP_LOG_H
#define TRIP_LOG_H

#include "../common.h"
#include <cstring>
#include <fstream>
#include <iomanip>
#include <string>

struct TripRecord {
    int tripId;
    int busId;
    int driverId;
    char date[16];
    int totalStops;
    int pickedUp;
    int dropped;
    int absent;
    int distanceKm;
};

// Doubly linked list of completed trip records, browsable forward & backward,
// sortable by date via Quick Sort, and persisted to data/trips.txt.
class TripLog {
private:
    struct Node {
        TripRecord data;
        Node* prev;
        Node* next;
    };

    Node* head;
    Node* tail;
    Node* cursor;
    int count;

    static void quickSortRecords(TripRecord arr[], int low, int high) {
        if (low >= high) {
            return;
        }
        int mid = low + (high - low) / 2;
        TripRecord pivot = arr[mid];
        int i = low;
        int j = high;
        while (i <= j) {
            while (true) {
                int cmp = std::strcmp(arr[i].date, pivot.date);
                if (cmp < 0 || (cmp == 0 && arr[i].tripId < pivot.tripId)) i++;
                else break;
            }
            while (true) {
                int cmp = std::strcmp(arr[j].date, pivot.date);
                if (cmp > 0 || (cmp == 0 && arr[j].tripId > pivot.tripId)) j--;
                else break;
            }
            if (i <= j) {
                TripRecord tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i++;
                j--;
            }
        }
        if (low < j) quickSortRecords(arr, low, j);
        if (i < high) quickSortRecords(arr, i, high);
    }

public:
    TripLog() : head(nullptr), tail(nullptr), cursor(nullptr), count(0) {}

    ~TripLog() {
        clear();
    }

    void clear() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
        head = tail = cursor = nullptr;
        count = 0;
    }

    bool append(const TripRecord& rec) {
        if (count >= MAX_TRIPS) {
            return false;
        }
        Node* node = new Node{rec, tail, nullptr};
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        if (cursor == nullptr) {
            cursor = head;
        }
        count++;
        return true;
    }

    bool removeTrip(int tripId) {
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->data.tripId == tripId) {
                if (curr->prev != nullptr) {
                    curr->prev->next = curr->next;
                } else {
                    head = curr->next;
                }
                if (curr->next != nullptr) {
                    curr->next->prev = curr->prev;
                } else {
                    tail = curr->prev;
                }
                if (cursor == curr) {
                    cursor = curr->next != nullptr ? curr->next : curr->prev;
                }
                delete curr;
                count--;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    int size() const { return count; }
    bool isEmpty() const { return count == 0; }

    // Bidirectional cursor browsing
    void resetToHead() { cursor = head; }
    void resetToTail() { cursor = tail; }

    const TripRecord* current() const {
        return cursor == nullptr ? nullptr : &cursor->data;
    }

    bool moveNext() {
        if (cursor == nullptr || cursor->next == nullptr) {
            return false;
        }
        cursor = cursor->next;
        return true;
    }

    bool movePrev() {
        if (cursor == nullptr || cursor->prev == nullptr) {
            return false;
        }
        cursor = cursor->prev;
        return true;
    }

    int toArray(TripRecord out[], int maxOut) const {
        if (out == nullptr || maxOut <= 0) {
            return 0;
        }
        int n = 0;
        Node* curr = head;
        while (curr != nullptr && n < maxOut) {
            out[n++] = curr->data;
            curr = curr->next;
        }
        return n;
    }

    // Quick sort trip logs chronologically by date (YYYY-MM-DD)
    void quickSortByDate() {
        if (count <= 1) {
            return;
        }
        TripRecord* arr = new TripRecord[count];
        int n = toArray(arr, count);
        quickSortRecords(arr, 0, n - 1);

        clear();
        for (int i = 0; i < n; i++) {
            append(arr[i]);
        }
        delete[] arr;
    }

    // Reports top-K longest logged routes by distanceKm (Req 7.5)
    int getLongestTrips(TripRecord out[], int k) const {
        if (k <= 0 || out == nullptr || count == 0) {
            return 0;
        }
        TripRecord* arr = new TripRecord[count];
        int n = toArray(arr, count);
        // Insertion sort descending by distanceKm
        for (int i = 1; i < n; i++) {
            TripRecord key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j].distanceKm < key.distanceKm) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
        int got = n < k ? n : k;
        for (int i = 0; i < got; i++) {
            out[i] = arr[i];
        }
        delete[] arr;
        return got;
    }

    int nextTripId() const {
        int maxId = 0;
        Node* curr = head;
        while (curr != nullptr) {
            if (curr->data.tripId > maxId) {
                maxId = curr->data.tripId;
            }
            curr = curr->next;
        }
        return maxId + 1;
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        file << count << '\n';
        Node* curr = head;
        while (curr != nullptr) {
            const TripRecord& r = curr->data;
            file << r.tripId << ' '
                 << r.busId << ' '
                 << r.driverId << ' '
                 << std::quoted(r.date) << ' '
                 << r.totalStops << ' '
                 << r.pickedUp << ' '
                 << r.dropped << ' '
                 << r.absent << ' '
                 << r.distanceKm << '\n';
            curr = curr->next;
        }
        return file.good();
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        int n = 0;
        if (!(file >> n) || n < 0 || n > MAX_TRIPS) {
            return false;
        }
        TripRecord temp[MAX_TRIPS];
        for (int i = 0; i < n; i++) {
            std::string dateStr;
            if (!(file >> temp[i].tripId >> temp[i].busId >> temp[i].driverId
                       >> std::quoted(dateStr) >> temp[i].totalStops
                       >> temp[i].pickedUp >> temp[i].dropped >> temp[i].absent
                       >> temp[i].distanceKm)) {
                return false;
            }
            if (temp[i].tripId <= 0 || temp[i].busId <= 0 || temp[i].distanceKm < 0 ||
                temp[i].totalStops < 0 || temp[i].pickedUp < 0 ||
                temp[i].dropped < 0 || temp[i].absent < 0 ||
                dateStr.empty() || dateStr.length() >= 16) {
                return false;
            }
            for (int j = 0; j < i; j++) {
                if (temp[j].tripId == temp[i].tripId) {
                    return false;
                }
            }
            std::strcpy(temp[i].date, dateStr.c_str());
        }

        std::string extraToken;
        if (file >> extraToken) {
            return false;
        }

        clear();
        for (int i = 0; i < n; i++) {
            append(temp[i]);
        }
        return true;
    }
};

#endif
