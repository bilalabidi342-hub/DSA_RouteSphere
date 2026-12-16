#ifndef TRANSPORT_SERVICE_H
#define TRANSPORT_SERVICE_H

#include "../students/student_manager.h"
#include "bus_manager.h"
#include "linked_queue.h"
#include "../routing/RoutingEngine.h"

// Coordinates M2 Student Assignment, Seat Capacity, FIFO Waiting Queue Promotion,
// and Nearest-Stop lookup using M1's RoutingEngine.
class TransportService {
private:
    LinkedQueue waitingQueue;

    int collectActiveStops(const RoutingEngine& routing, int depotId, int outStops[]) const {
        int count = 0;
        int total = routing.stopCount();
        for (int i = 0; i < total && count < MAX_STOPS; i++) {
            int id = -1, x = 0, y = 0;
            char name[MAX_NAME];
            if (routing.getStopAt(i, id, name, x, y) && id != depotId) {
                outStops[count++] = id;
            }
        }
        return count;
    }

public:
    void clearWaitingQueue() {
        waitingQueue.clear();
    }

    int waitingCount() const {
        return waitingQueue.size();
    }

    int getWaitingStudentIds(int outIds[], int maxOut) const {
        return waitingQueue.toArray(outIds, maxOut);
    }

    // Rebuilds waiting queue from loaded StudentManager state (preserves waitlist order by load order).
    void syncWaitingQueueFromStudents(const StudentManager& students) {
        waitingQueue.clear();
        for (int i = 0; i < students.getTotalStudents(); i++) {
            const Student* s = students.getStudentAt(i);
            if (s != nullptr && s->isWaiting()) {
                waitingQueue.enqueue(s->getId());
            }
        }
    }

    // Resolves the nearest reachable bus stop from homeStopId using Dijkstra.
    // If homeStopId is already a reachable stop in routing (not the depot), returns homeStopId.
    // Otherwise searches active candidate stops via RoutingEngine::nearestStop.
    int findNearestBusStop(
        RoutingEngine& routing,
        int depotId,
        int homeStopId
    ) const {
        if (!routing.hasStop(homeStopId)) {
            return -1;
        }
        if (homeStopId != depotId && routing.isReachable(depotId, homeStopId)) {
            return homeStopId;
        }
        int candidates[MAX_STOPS];
        int n = collectActiveStops(routing, depotId, candidates);
        int nearest = routing.nearestStop(homeStopId, candidates, n);
        if (nearest != -1 && routing.isReachable(depotId, nearest)) {
            return nearest;
        }
        return -1;
    }

    // Assigns an existing student to a bus with a free seat, or places them in the FIFO waiting queue.
    // Returns true if assigned to a bus, false if waitlisted (or invalid).
    bool assignStudent(
        StudentManager& students,
        BusManager& buses,
        RoutingEngine& routing,
        int studentId,
        int depotId = 1
    ) {
        Student* s = students.findStudent(studentId);
        if (s == nullptr) {
            return false;
        }

        // If already assigned to a valid bus, keep assignment
        if (s->getBusId() != -1 && !s->isWaiting()) {
            return true;
        }

        int nearest = findNearestBusStop(routing, depotId, s->getHomeStopId());
        if (nearest == -1) {
            return false;
        }
        s->setAssignedStopId(nearest);

        int busId = buses.findFirstBusWithFreeSeat();
        if (busId != -1 && buses.allocateSeat(busId)) {
            s->setBusId(busId);
            s->setWaiting(false);
            waitingQueue.removeValue(studentId);
            return true;
        }

        // All buses full -> FIFO waiting queue
        s->setBusId(-1);
        s->setWaiting(true);
        if (!waitingQueue.contains(studentId)) {
            waitingQueue.enqueue(studentId);
        }
        return false;
    }

    // Registers a new student and immediately assigns them to nearest stop & bus (or waitlist).
    bool registerStudent(
        StudentManager& students,
        BusManager& buses,
        RoutingEngine& routing,
        int id,
        const char* name,
        const char* className,
        int homeStopId,
        int parentId = -1,
        int depotId = 1
    ) {
        if (findNearestBusStop(routing, depotId, homeStopId) == -1) {
            return false;
        }
        Student s(id, name, className, homeStopId, parentId);
        if (!students.addStudent(s)) {
            return false;
        }
        assignStudent(students, buses, routing, id, depotId);
        return true;
    }

    // Promotes as many waitlisted students as possible in strict FIFO order.
    int promoteWaiting(
        StudentManager& students,
        BusManager& buses,
        RoutingEngine& routing,
        int depotId = 1
    ) {
        int promoted = 0;
        while (!waitingQueue.isEmpty()) {
            int busId = buses.findFirstBusWithFreeSeat();
            if (busId == -1) {
                break;
            }
            int nextStudentId = -1;
            if (!waitingQueue.dequeue(nextStudentId)) {
                break;
            }
            Student* s = students.findStudent(nextStudentId);
            if (s == nullptr || !s->isWaiting()) {
                continue;
            }
            if (assignStudent(students, buses, routing, nextStudentId, depotId)) {
                promoted++;
            } else {
                // Could not allocate; put back? Shouldn't happen since findFirstBusWithFreeSeat succeeded.
                break;
            }
        }
        return promoted;
    }

    // Removes a student, frees their bus seat if assigned, and promotes the front of waitingQueue.
    bool removeStudent(
        StudentManager& students,
        BusManager& buses,
        RoutingEngine& routing,
        int studentId,
        int depotId = 1
    ) {
        Student* s = students.findStudent(studentId);
        if (s == nullptr) {
            return false;
        }
        int oldBusId = s->getBusId();
        bool wasWaiting = s->isWaiting();

        if (!students.deleteStudent(studentId)) {
            return false;
        }

        if (wasWaiting) {
            waitingQueue.removeValue(studentId);
        } else if (oldBusId != -1) {
            buses.freeSeat(oldBusId);
            promoteWaiting(students, buses, routing, depotId);
        }
        return true;
    }

    // Adds a new bus and immediately promotes waitlisted students into its free seats.
    bool addBusAndPromote(
        StudentManager& students,
        BusManager& buses,
        RoutingEngine& routing,
        const Bus& bus,
        int depotId = 1
    ) {
        if (!buses.addBus(bus)) {
            return false;
        }
        promoteWaiting(students, buses, routing, depotId);
        return true;
    }

    // Removes a bus, unassigns its riders into waitlist or reassigns them to other available buses.
    bool removeBusAndReassign(
        StudentManager& students,
        BusManager& buses,
        RoutingEngine& routing,
        int busId,
        int depotId = 1
    ) {
        int riderIds[MAX_STUDENTS];
        int riderCount = students.getStudentsOnBus(busId, riderIds, MAX_STUDENTS);
        if (!buses.removeBus(busId)) {
            return false;
        }
        for (int i = 0; i < riderCount; i++) {
            Student* s = students.findStudent(riderIds[i]);
            if (s != nullptr) {
                s->setBusId(-1);
                s->setWaiting(false);
                assignStudent(students, buses, routing, riderIds[i], depotId);
            }
        }
        return true;
    }

    int studentsAtStop(const StudentManager& students, int stopId) const {
        return students.studentsAtStop(stopId);
    }

    int busLoad(const BusManager& buses, int busId) const {
        return buses.busLoad(busId);
    }

    bool freeSeat(BusManager& buses, int busId) const {
        return buses.freeSeat(busId);
    }
};

#endif
