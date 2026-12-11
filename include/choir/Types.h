#ifndef CHOIR__TYPES_H_
#define CHOIR__TYPES_H_


#include "API.h"

typedef struct ChoirString {
    const char* data;
    size_t count;
} ChoirString;

typedef struct ChoirStrings {
    ChoirAllocatorRef allocator;
    ChoirString* data;
    size_t capacity, count;
} ChoirStrings;

typedef struct ChoirDString {
    ChoirAllocatorRef allocator;
    char* data;
    size_t capacity, count;
} ChoirDString;


#endif /* CHOIR__TYPES_H_*/
