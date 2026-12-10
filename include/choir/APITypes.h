#ifndef CHOIR__API_TYPES_H_
#define CHOIR__API_TYPES_H_


#include <stdint.h>

typedef int32_t ChoirBool;

typedef struct ChoirAllocator {
    void* userdata;
    void* (*callback) (void* userdata, void* memory, size_t size, size_t alignment);
} ChoirAllocator;

typedef const ChoirAllocator* ChoirAllocatorRef;


#endif /* CHOIR__API_TYPES_H_ */
