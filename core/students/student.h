#ifndef STUDENT_H
#define STUDENT_H

#include "../common.h"
#include <cstring>

class Student {
private:
    int id;
    char name[MAX_NAME];
    char className[MAX_CLASS];
    int homeStopId;
    int assignedStopId;
    int busId;
    int parentId;
    bool waiting;
    TripMark tripMark;

    static void safeCopy(char* dst, int cap, const char* src) {
        if (src == nullptr) {
            dst[0] = '\0';
            return;
        }
        std::strncpy(dst, src, static_cast<size_t>(cap - 1));
        dst[cap - 1] = '\0';
    }

public:
    Student()
        : id(0), homeStopId(-1), assignedStopId(-1), busId(-1),
          parentId(-1), waiting(false), tripMark(MARK_NONE) {
        name[0] = '\0';
        className[0] = '\0';
    }

    Student(
        int studentId,
        const char* studentName,
        const char* studentClass,
        int homeStop,
        int parentAccountId = -1
    )
        : id(studentId), homeStopId(homeStop), assignedStopId(homeStop),
          busId(-1), parentId(parentAccountId), waiting(false), tripMark(MARK_NONE) {
        safeCopy(name, MAX_NAME, studentName);
        safeCopy(className, MAX_CLASS, studentClass);
    }

    int getId() const { return id; }
    const char* getName() const { return name; }
    const char* getClassName() const { return className; }
    int getHomeStopId() const { return homeStopId; }
    int getAssignedStopId() const { return assignedStopId; }
    int getBusId() const { return busId; }
    int getParentId() const { return parentId; }
    bool isWaiting() const { return waiting; }
    TripMark getTripMark() const { return tripMark; }

    void setHomeStopId(int stopId) { homeStopId = stopId; }
    void setAssignedStopId(int stopId) { assignedStopId = stopId; }
    void setBusId(int bId) { busId = bId; }
    void setParentId(int pId) { parentId = pId; }
    void setWaiting(bool w) { waiting = w; }
    void setTripMark(TripMark m) { tripMark = m; }
};

#endif
