#ifndef SORTING_H
#define SORTING_H

#include "../students/student.h"
#include "bus.h"
#include <cstring>

// Custom sorting & searching algorithms written from scratch (no STL <algorithm>).
namespace FleetSorting {

    inline void mergeStudentsByName(Student arr[], Student tmp[], int left, int mid, int right) {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            int cmp = std::strcmp(arr[i].getName(), arr[j].getName());
            if (cmp < 0 || (cmp == 0 && arr[i].getId() <= arr[j].getId())) {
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

    inline void mergeSortStudentsByNameRec(Student arr[], Student tmp[], int left, int right) {
        if (left >= right) {
            return;
        }
        int mid = left + (right - left) / 2;
        mergeSortStudentsByNameRec(arr, tmp, left, mid);
        mergeSortStudentsByNameRec(arr, tmp, mid + 1, right);
        mergeStudentsByName(arr, tmp, left, mid, right);
    }

    inline void mergeSortStudentsByName(Student arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        Student* tmp = new Student[n];
        mergeSortStudentsByNameRec(arr, tmp, 0, n - 1);
        delete[] tmp;
    }

    inline void mergeStudentsById(Student arr[], Student tmp[], int left, int mid, int right) {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            if (arr[i].getId() <= arr[j].getId()) {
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

    inline void mergeSortStudentsByIdRec(Student arr[], Student tmp[], int left, int right) {
        if (left >= right) {
            return;
        }
        int mid = left + (right - left) / 2;
        mergeSortStudentsByIdRec(arr, tmp, left, mid);
        mergeSortStudentsByIdRec(arr, tmp, mid + 1, right);
        mergeStudentsById(arr, tmp, left, mid, right);
    }

    inline void mergeSortStudentsById(Student arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        Student* tmp = new Student[n];
        mergeSortStudentsByIdRec(arr, tmp, 0, n - 1);
        delete[] tmp;
    }

    // Sorts buses descending by occupied load (highest load first), breaking ties by ID ascending.
    inline void mergeBusesByLoad(Bus arr[], Bus tmp[], int left, int mid, int right) {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            bool takeLeft = false;
            if (arr[i].getOccupied() > arr[j].getOccupied()) {
                takeLeft = true;
            } else if (arr[i].getOccupied() == arr[j].getOccupied() &&
                       arr[i].getId() <= arr[j].getId()) {
                takeLeft = true;
            }
            tmp[k++] = takeLeft ? arr[i++] : arr[j++];
        }
        while (i <= mid) tmp[k++] = arr[i++];
        while (j <= right) tmp[k++] = arr[j++];
        for (int p = left; p <= right; p++) {
            arr[p] = tmp[p];
        }
    }

    inline void mergeSortBusesByLoadRec(Bus arr[], Bus tmp[], int left, int right) {
        if (left >= right) {
            return;
        }
        int mid = left + (right - left) / 2;
        mergeSortBusesByLoadRec(arr, tmp, left, mid);
        mergeSortBusesByLoadRec(arr, tmp, mid + 1, right);
        mergeBusesByLoad(arr, tmp, left, mid, right);
    }

    inline void mergeSortBusesByLoad(Bus arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        Bus* tmp = new Bus[n];
        mergeSortBusesByLoadRec(arr, tmp, 0, n - 1);
        delete[] tmp;
    }

    // Insertion sort for small or nearly-sorted student lists
    inline void insertionSortStudentsByName(Student arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        for (int i = 1; i < n; i++) {
            Student key = arr[i];
            int j = i - 1;
            while (j >= 0 && std::strcmp(arr[j].getName(), key.getName()) > 0) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    // Insertion sort for small or nearly-sorted bus lists (descending by load)
    inline void insertionSortBusesByLoad(Bus arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        for (int i = 1; i < n; i++) {
            Bus key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j].getOccupied() < key.getOccupied()) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    // Binary search on a student array sorted by name
    inline int binarySearchStudentByName(const Student sortedArr[], int n, const char* targetName) {
        if (sortedArr == nullptr || n <= 0 || targetName == nullptr) {
            return -1;
        }
        int left = 0;
        int right = n - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            int cmp = std::strcmp(sortedArr[mid].getName(), targetName);
            if (cmp == 0) {
                return mid;
            }
            if (cmp < 0) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

    // Binary search on a student array sorted by ID
    inline int binarySearchStudentById(const Student sortedArr[], int n, int targetId) {
        if (sortedArr == nullptr || n <= 0) {
            return -1;
        }
        int left = 0;
        int right = n - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (sortedArr[mid].getId() == targetId) {
                return mid;
            }
            if (sortedArr[mid].getId() < targetId) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

    // Integer Merge Sort and Bubble Sort (for benchmark comparison)
    inline void mergeInts(int arr[], int tmp[], int left, int mid, int right) {
        int i = left, j = mid + 1, k = left;
        while (i <= mid && j <= right) {
            tmp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
        }
        while (i <= mid) tmp[k++] = arr[i++];
        while (j <= right) tmp[k++] = arr[j++];
        for (int p = left; p <= right; p++) {
            arr[p] = tmp[p];
        }
    }

    inline void mergeSortIntRec(int arr[], int tmp[], int left, int right) {
        if (left >= right) {
            return;
        }
        int mid = left + (right - left) / 2;
        mergeSortIntRec(arr, tmp, left, mid);
        mergeSortIntRec(arr, tmp, mid + 1, right);
        mergeInts(arr, tmp, left, mid, right);
    }

    inline void mergeSortIntArray(int arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        int* tmp = new int[n];
        mergeSortIntRec(arr, tmp, 0, n - 1);
        delete[] tmp;
    }

    inline void bubbleSortIntArray(int arr[], int n) {
        if (arr == nullptr || n <= 1) {
            return;
        }
        for (int i = 0; i < n - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int t = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = t;
                    swapped = true;
                }
            }
            if (!swapped) {
                break;
            }
        }
    }
}

#endif
