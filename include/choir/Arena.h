#ifndef CHOIR__ARENA_H_
#define CHOIR__ARENA_H_


#include "API.h"
#include "Opaque.h"

CHOIR_HEADER_BEGIN

CHOIR_API ChoirArenaRef  choirArena_Create      (ChoirAllocatorRef allocator, size_t page_size);
CHOIR_API void           choirArena_Destroy     (ChoirArenaRef arena);
CHOIR_API void           choirArena_Reset       (ChoirArenaRef arena);
CHOIR_API ChoirAllocator choirArena_AsAllocator (ChoirArenaRef arena);
CHOIR_API void*          choirArena_Alloc       (ChoirArenaRef arena, size_t size);

CHOIR_HEADER_END


#endif /* CHOIR__ARENA_H_ */
