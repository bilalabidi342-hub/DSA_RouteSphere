#ifndef TRIP_MANAGER_H
#define TRIP_MANAGER_H

#include "../routing/ArrayQueue.h"
#include "../routing/CircularList.h"
#include "../students/student_manager.h"
#include "linked_stack.h"
#include "trip_log.h"
#include <cstring>

// Manages active daily bus trip (ArrayQueue of stops, LinkedStack undo) and logs completed trips.
class TripManager {
private:
    bool active;
    int activeBusId;
    int activeDriverId;
    char activeDate[16];
    int plannedDistanceKm;
    int totalStopsCount;
    int pickedUpCount;
    int droppedCount;
    int absentCount;

    ArrayQueue remainingStops;
    LinkedStack undoStack;
    TripLog log;

    void adjustCounters(TripMark mark, int delta) {
        if (mark == MARK_PICKUP) pickedUpCount += delta;
        else if (mark == MARK_DROP) droppedCount += delta;
        else if (mark == MARK_ABSENT) absentCount += delta;
    }

    bool applyMark(StudentManager& students, int studentId, TripMark newMark) {
        if (!active) {
            return false;
        }
        Student* s = students.findStudent(studentId);
        if (s == nullptr || s->isWaiting()) {
            return false;
        }
        if (s->getBusId() != -1 && s->getBusId() != activeBusId) {
            return false;
        }
        TripMark prevMark = s->getTripMark();
        UndoEntry entry{studentId, currentStop(), prevMark, newMark};
        undoStack.push(entry);

        adjustCounters(prevMark, -1);
        adjustCounters(newMark, +1);
        s->setTripMark(newMark);
        return true;
    }

public:
    TripManager()
        : active(false), activeBusId(-1), activeDriverId(-1),
          plannedDistanceKm(0), totalStopsCount(0),
          pickedUpCount(0), droppedCount(0), absentCount(0) {
        activeDate[0] = '\0';
    }

    // Starts a trip by reading directly from Person A's CircularList nodes into ArrayQueue.
    bool startTrip(
        int busId,
        int driverId,
        const CircularList& route,
        int distanceKm,
        const char* date
    ) {
        if (route.isEmpty() || date == nullptr || date[0] == '\0') {
            return false;
        }
        while (!remainingStops.isEmpty()) {
            remainingStops.dequeue();
        }
        undoStack.clear();

        const CircularList::Node* curr = route.head();
        int n = route.size();
        for (int i = 0; i < n && curr != nullptr; i++) {
            if (!remainingStops.enqueue(curr->stopId)) {
                while (!remainingStops.isEmpty()) {
                    remainingStops.dequeue();
                }
                return false;
            }
            curr = curr->next;
        }

        active = true;
        activeBusId = busId;
        activeDriverId = driverId;
        plannedDistanceKm = distanceKm;
        totalStopsCount = n;
        pickedUpCount = 0;
        droppedCount = 0;
        absentCount = 0;
        std::strncpy(activeDate, date, 15);
        activeDate[15] = '\0';
        return true;
    }

    bool isTripActive() const { return active; }
    int getActiveBusId() const { return activeBusId; }
    int getActiveDriverId() const { return activeDriverId; }
    int remainingStopCount() const { return remainingStops.size(); }
    int currentStop() const { return remainingStops.peek(); }
    int getPickedUpCount() const { return pickedUpCount; }
    int getDroppedCount() const { return droppedCount; }
    int getAbsentCount() const { return absentCount; }
    int getUndoSize() const { return undoStack.size(); }

    int advanceStop() {
        if (!active) {
            return -1;
        }
        return remainingStops.dequeue();
    }

    bool markPickup(StudentManager& students, int studentId) {
        return applyMark(students, studentId, MARK_PICKUP);
    }

    bool markDrop(StudentManager& students, int studentId) {
        return applyMark(students, studentId, MARK_DROP);
    }

    bool markAbsent(StudentManager& students, int studentId) {
        return applyMark(students, studentId, MARK_ABSENT);
    }

    bool undo(StudentManager& students) {
        if (!active) {
            return false;
        }
        UndoEntry entry{};
        if (!undoStack.pop(entry)) {
            return false;
        }
        Student* s = students.findStudent(entry.studentId);
        if (s == nullptr) {
            return false;
        }
        adjustCounters(entry.newMark, -1);
        adjustCounters(entry.previousMark, +1);
        s->setTripMark(entry.previousMark);
        return true;
    }

    bool completeTrip() {
        if (!active) {
            return false;
        }
        TripRecord rec{};
        rec.tripId = log.nextTripId();
        rec.busId = activeBusId;
        rec.driverId = activeDriverId;
        std::strncpy(rec.date, activeDate, 15);
        rec.date[15] = '\0';
        rec.totalStops = totalStopsCount;
        rec.pickedUp = pickedUpCount;
        rec.dropped = droppedCount;
        rec.absent = absentCount;
        rec.distanceKm = plannedDistanceKm;

        bool ok = log.append(rec);
        active = false;
        while (!remainingStops.isEmpty()) {
            remainingStops.dequeue();
        }
        undoStack.clear();
        return ok;
    }

    TripLog& getLog() { return log; }
    const TripLog& getLog() const { return log; }
};

#endif
