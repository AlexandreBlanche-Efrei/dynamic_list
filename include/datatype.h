#ifndef DATATYPE_H
#define DATATYPE_H

#include <stdio.h>

// Data type
typedef int Type;

// Data container
// (to enable forward declaration)
typedef struct S {
    Type value;
} T;

inline void print_T(T value) {
    printf("%d", value.value);
}

#endif