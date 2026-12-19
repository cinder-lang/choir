#ifndef CHOIR__STRING_H_
#define CHOIR__STRING_H_


#include "API.h"
#include "Opaque.h"
#include "Types.h"

#define CHOIR_STR_FMT         "%.*s"
#define CHOIR_STR_ARG(Str)    (int) (Str).count, (Str).data

#define CHOIR_STR_EMPTY       ((ChoirString) { 0 })
#define CHOIR_STR_CONST(Lit)  ((ChoirString) { .data = "" Lit "", .count = sizeof(Lit) - 1 })

#define CHOIR_STR_SLICE_MAX   ((size_t) -1)

CHOIR_HEADER_BEGIN

CHOIR_API ChoirString  choirString                          (const char* cstring);
CHOIR_API ChoirString  choirString_FromData                 (const char* data, size_t count);

CHOIR_API ChoirString  choirString_CopyString               (ChoirAllocatorRef allocator, ChoirString string);
CHOIR_API ChoirString  choirString_CopyData                 (ChoirAllocatorRef allocator, const char* data, size_t count);
CHOIR_API ChoirString  choirString_CopyCString              (ChoirAllocatorRef allocator, const char* cstring);
CHOIR_API ChoirString  choirString_CopyDString              (ChoirAllocatorRef allocator, ChoirDString* dstring);

CHOIR_API ChoirBool    choirString_Equals                   (ChoirString a, ChoirString b);
CHOIR_API ChoirBool    choirString_EqualsCString            (ChoirString a, const char* b);
CHOIR_API ChoirBool    choirString_StartsWith               (ChoirString a, ChoirString b);
CHOIR_API ChoirBool    choirString_StartsWithCString        (ChoirString a, const char* b);
CHOIR_API ChoirBool    choirString_EndsWith                 (ChoirString a, ChoirString b);
CHOIR_API ChoirBool    choirString_EndsWithCString          (ChoirString a, const char* b);
CHOIR_API ChoirBool    choirString_Contains                 (ChoirString a, ChoirString b);
CHOIR_API ChoirBool    choirString_ContainsCString          (ChoirString a, const char* b);
CHOIR_API size_t       choirString_IndexOf                  (ChoirString string, char c);
CHOIR_API size_t       choirString_LastIndexOf              (ChoirString string, char c);
CHOIR_API ChoirString  choirString_Slice                    (ChoirString string, size_t offset, size_t length);
CHOIR_API ChoirString  choirString_TrimRight                (ChoirString string);
CHOIR_API size_t       choirString_SplitInto                (ChoirString string, char c, ChoirString* pieces, size_t pieces_capacity);
CHOIR_API ChoirString  choirString_TakeUntil                (ChoirString* string, char c);

CHOIR_API void         choirDString_Deinit                  (ChoirDString* dstring);
CHOIR_API ChoirString  choirDString_AsString                (ChoirDString* dstring);
CHOIR_API size_t       choirDString_Append                  (ChoirDString* dstring, const char* cstring);
CHOIR_API size_t       choirDString_AppendNull              (ChoirDString* dstring);
CHOIR_API size_t       choirDString_AppendChar              (ChoirDString* dstring, char c);
CHOIR_API size_t       choirDString_AppendString            (ChoirDString* dstring, ChoirString string);
CHOIR_API size_t       choirDString_AppendCString           (ChoirDString* dstring, const char* cstring);
CHOIR_API size_t       choirDString_AppendFormat            (ChoirDString* dstring, const char* format, ...);

CHOIR_HEADER_END


#endif /* CHOIR__STRING_H_ */
