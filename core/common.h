#ifndef COMMON_H
#define COMMON_H

const int MAX_NAME  = 32;
const int MAX_STOPS = 64;

enum Role { ROLE_PARENT = 0, ROLE_DRIVER = 1, ROLE_ADMIN = 2 };

struct Path {            // result of any route query
    int  stops[MAX_STOPS];
    int  len;            // number of stops in the path
    int  distance;       // total km (whole numbers)
    bool found;
};

#endif