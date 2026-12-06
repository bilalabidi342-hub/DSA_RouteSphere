
#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

class StudentManager
{
private:
    vector<Student> students;

public:
    bool addStudent(Student student)
    {
        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].getId() == student.getId())
                return false;
        }

        students.push_back(student);
        return true;
    }

    void displayStudents()
    {
        if (students.empty())
        {
            cout << "No students found.\n";
            return;
        }

        for (int i = 0; i < students.size(); i++)
        {
            cout << "\nID: " << students[i].getId();
            cout << "\nName: " << students[i].getName();
            cout << "\nClass: " << students[i].getClassName();
            cout << "\nPickup Point: " << students[i].getPickupPoint();
            cout << "\n-------------------------\n";
        }
    }

    Student* findStudent(int id)
    {
        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].getId() == id)
                return &students[i];
        }

        return nullptr;
    }

    bool deleteStudent(int id)
    {
        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].getId() == id)
            {
                students.erase(students.begin() + i);
                return true;
            }
        }

        return false;
    }

    int getTotalStudents()
    {
        return students.size();
    }

    const vector<Student>& getStudents() const
    {
        return students;
    }

    bool saveToFile(string filename)
    {
        ofstream file(filename);

        if (!file.is_open())
            return false;

        for (const Student& student : students)
        {
            file << student.getId() << " "
                 << quoted(student.getName()) << " "
                 << quoted(student.getClassName()) << " "
                 << quoted(student.getPickupPoint()) << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(string filename)
    {
        ifstream file(filename);

        if (!file.is_open())
            return false;

        students.clear();

        int id;
        string name, className, pickupPoint;

        while (file >> id
                    >> quoted(name)
                    >> quoted(className)
                    >> quoted(pickupPoint))
        {
            addStudent(Student(id, name, className, pickupPoint));
        }

        file.close();
        return true;
    }
};

#endif
