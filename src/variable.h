#ifndef VARIABLE_H
#define VARIABLE_H

struct Variable
{
    int stackLoc;

    inline explicit Variable (int LOCATION) : stackLoc(LOCATION) {}
};


#endif