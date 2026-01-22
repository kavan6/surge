#ifndef VARIABLE_H
#define VARIABLE_H

struct Variable
{
    size_t stackLoc;

    inline explicit Variable (size_t LOCATION) : stackLoc(LOCATION) {}
};


#endif