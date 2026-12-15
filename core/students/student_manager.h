#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"
#include "student_hash_map.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <string>

class StudentManager {
private:
    Student students[MAX_STUDENTS];
    int totalStudents;
    StudentHashMap idMap;

    void rebuildMap() {
        idMap.clear();
        for (int i = 0; i < totalStudents; i++) {
            idMap.insertOrUpdate(students[i].getId(), i);
        }
    }

public:
    StudentManager() : totalStudents(0) {}

    static bool isBlank(const char* s) {
        if (s == nullptr || s[0] == '\0') return true;
        for (int i = 0; s[i] != '\0'; i++) {
            if (!std::isspace(static_cast<unsigned char>(s[i]))) return false;
        }
        return true;
    }

    bool addStudent(const Student& student) {
        if (student.getId() <= 0 ||
            isBlank(student.getName()) ||
            isBlank(student.getClassName())) {
            return false;
        }
        if (totalStudents >= MAX_STUDENTS) {
            return false;
        }
        if (idMap.contains(student.getId())) {
            return false;
        }

        int idx = totalStudents++;
        students[idx] = student;
        idMap.insertOrUpdate(student.getId(), idx);
        return true;
    }

    Student* findStudent(int id) {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return nullptr;
        }
        return &students[idx];
    }

    const Student* findStudent(int id) const {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return nullptr;
        }
        return &students[idx];
    }

    bool deleteStudent(int id) {
        int idx = -1;
        if (!idMap.get(id, idx)) {
            return false;
        }

        int last = totalStudents - 1;
        if (idx != last) {
            students[idx] = students[last];
        }
        totalStudents--;
        rebuildMap();
        return true;
    }

    int getTotalStudents() const {
        return totalStudents;
    }

    Student* getStudentAt(int index) {
        if (index < 0 || index >= totalStudents) {
            return nullptr;
        }
        return &students[index];
    }

    const Student* getStudentAt(int index) const {
        if (index < 0 || index >= totalStudents) {
            return nullptr;
        }
        return &students[index];
    }

    int studentsAtStop(int stopId) const {
        int count = 0;
        for (int i = 0; i < totalStudents; i++) {
            if (students[i].getAssignedStopId() == stopId &&
                students[i].getTripMark() != MARK_ABSENT) {
                count++;
            }
        }
        return count;
    }

    int getStudentsAtStop(int stopId, int outIds[], int maxOut) const {
        if (outIds == nullptr || maxOut <= 0) {
            return 0;
        }
        int count = 0;
        for (int i = 0; i < totalStudents && count < maxOut; i++) {
            if (students[i].getAssignedStopId() == stopId) {
                outIds[count++] = students[i].getId();
            }
        }
        return count;
    }

    int getStudentsOnBus(int busId, int outIds[], int maxOut) const {
        if (outIds == nullptr || maxOut <= 0) {
            return 0;
        }
        int count = 0;
        for (int i = 0; i < totalStudents && count < maxOut; i++) {
            if (students[i].getBusId() == busId && !students[i].isWaiting()) {
                outIds[count++] = students[i].getId();
            }
        }
        return count;
    }

    void clear() {
        totalStudents = 0;
        idMap.clear();
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << totalStudents << '\n';
        for (int i = 0; i < totalStudents; i++) {
            file << students[i].getId() << ' '
                 << std::quoted(students[i].getName()) << ' '
                 << std::quoted(students[i].getClassName()) << ' '
                 << students[i].getHomeStopId() << ' '
                 << students[i].getAssignedStopId() << ' '
                 << students[i].getBusId() << ' '
                 << students[i].getParentId() << ' '
                 << (students[i].isWaiting() ? 1 : 0) << '\n';
        }

        return file.good();
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        int count = 0;
        if (!(file >> count) || count < 0 || count > MAX_STUDENTS) {
            return false;
        }

        Student temp[MAX_STUDENTS];
        StudentHashMap tempMap;

        for (int i = 0; i < count; i++) {
            int id = 0, homeStop = -1, assignedStop = -1, busId = -1, parentId = -1, waitInt = 0;
            std::string name, className;
            if (!(file >> id >> std::quoted(name) >> std::quoted(className)
                       >> homeStop >> assignedStop >> busId >> parentId >> waitInt)) {
                return false;
            }
            if (id <= 0 || name.empty() || name.length() >= MAX_NAME ||
                className.empty() || className.length() >= MAX_CLASS ||
                (waitInt != 0 && waitInt != 1)) {
                return false;
            }
            if (tempMap.contains(id)) {
                return false;
            }
            Student s(id, name.c_str(), className.c_str(), homeStop, parentId);
            s.setAssignedStopId(assignedStop);
            s.setBusId(busId);
            s.setWaiting(waitInt == 1);
            temp[i] = s;
            tempMap.insertOrUpdate(id, i);
        }

        std::string extraToken;
        if (file >> extraToken) {
            return false;
        }

        clear();
        for (int i = 0; i < count; i++) {
            addStudent(temp[i]);
        }
        return true;
    }
};

#endif
