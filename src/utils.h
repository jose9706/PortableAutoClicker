#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>
#include <stdlib.h>
#ifdef __APPLE__
#include "osx_utils.h"
#endif
#ifdef _WIN64
#include "win_utils.h"
#endif

static inline bool IsGetNumber(const char* str, long* res)
{
    if (str == NULL || *str == '\0' || res == NULL)
    {
        return false;
    }

    char* endptr;
    long temp = strtol(str, &endptr, 10);
    if (*endptr == '\0') // is number
    {
        *res = temp;
        return true;
    }

    return false;
}

#endif //UTILS_H
