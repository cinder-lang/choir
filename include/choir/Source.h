#ifndef CHOIR__SOURCE_H_
#define CHOIR__SOURCE_H_


#include "API.h"
#include "Opaque.h"

#include "String.h"

typedef struct ChoirLocation {
    ChoirSourceRef source;
    uint64_t offset;
    uint64_t length;
} ChoirLocation;

typedef struct ChoirLocationSeekInfo {
    uint64_t line;
    uint64_t column;
    ChoirString line_text;
} ChoirLocationSeekInfo;

CHOIR_API ChoirSourceRef         choirSource_CreateFromFile (ChoirAllocatorRef allocator, const char* file_path);
CHOIR_API ChoirSourceRef         choirSource_CreateFromData (ChoirAllocatorRef allocator, const char* name, const char* text);
CHOIR_API void                   choirSource_Destroy        (ChoirSourceRef source);
CHOIR_API ChoirString            choirSource_GetName        (ChoirSourceRef source);
CHOIR_API ChoirString            choirSource_GetText        (ChoirSourceRef source);

CHOIR_API ChoirString            choirLocation_GetSpelling (ChoirLocation location);
CHOIR_API ChoirLocationSeekInfo  choirLocation_SeekSource  (ChoirLocation location);


#endif /* CHOIR__SOURCE_H_ */
