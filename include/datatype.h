#ifndef DATATYPE_H
#define DATATYPE_H

#include <stdio.h>

// Data type
typedef int Type;
#define FORMAT "%d"

// Data container
// (to enable forward declaration)
typedef struct S {
    Type value;
} T;

inline void print_T(T value) {
    printf(FORMAT, value.value);
}

#endif