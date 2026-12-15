#ifndef COMMON_H
#define COMMON_H

const int MAX_NAME     = 32;
const int MAX_STOPS    = 64;
const int MAX_PASSWORD = 32;
const int MAX_CLASS    = 24;
const int MAX_REG      = 24;
const int MAX_BUSES    = 64;
const int MAX_STUDENTS = 256;
const int MAX_USERS    = 256;
const int MAX_TRIPS    = 256;
const int AVG_SPEED_KMH = 40;

enum Role { ROLE_PARENT = 0, ROLE_DRIVER = 1, ROLE_ADMIN = 2 };

enum TripMark { MARK_NONE = 0, MARK_PICKUP = 1, MARK_DROP = 2, MARK_ABSENT = 3 };

struct Path {            // result of any route query
    int  stops[MAX_STOPS];
    int  len;            // number of stops in the path
    int  distance;       // total km (whole numbers)
    bool found;
};

#endif
