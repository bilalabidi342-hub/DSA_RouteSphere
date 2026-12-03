
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
using namespace std;

class Student
{
private:
    int id;
    string name;
    string className;
    string pickupPoint;

public:
    Student(int id, string name, string className, string pickupPoint)
    {
        this->id = id;
        this->name = name;
        this->className = className;
        this->pickupPoint = pickupPoint;
    }

    int getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    string getClassName() const
    {
        return className;
    }

    string getPickupPoint() const
    {
        return pickupPoint;
    }
};

#endif
