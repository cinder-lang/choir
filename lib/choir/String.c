#include <ctype.h>
#include <string.h>

#include <choir/String.h>

#include "Internal.h"

CHOIR_API ChoirString
choirString (const char* cstring)
{
    return (ChoirString) {
        .data = cstring,
        .count = strlen(cstring),
    };
}

CHOIR_API ChoirString
choirString_FromData (const char* data, size_t count)
{
    return (ChoirString) {
        .data = data,
        .count = count,
    };
}

CHOIR_API ChoirString
choirString_CopyData (ChoirAllocatorRef allocator, const char* data, size_t count)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    char* new_data = choirAlloc(allocator, count);
    memcpy(new_data, data, count);
    return choirString_FromData(new_data, count);
}

CHOIR_API ChoirString
choirString_CopyString (ChoirAllocatorRef allocator, ChoirString string)
{
    return choirString_CopyData(allocator, string.data, string.count);
}

CHOIR_API ChoirString
choirString_CopyCString (ChoirAllocatorRef allocator, const char* cstring)
{
    return choirString_CopyData(allocator, cstring, strlen(cstring));
}

CHOIR_API ChoirString
choirString_CopyDString (ChoirAllocatorRef allocator, ChoirDString* dstring)
{
    return choirString_CopyData(allocator, dstring->data, dstring->count);
}

CHOIR_API ChoirBool
choirString_Equals (ChoirString a, ChoirString b)
{
    if (a.count != b.count) return CHOIR_FALSE;
    return 0 == strncmp(a.data, b.data, a.count);
}

CHOIR_API ChoirBool
choirString_EqualsCString (ChoirString a, const char* b)
{
    size_t b_count = strlen(b);
    if (a.count != b_count) return CHOIR_FALSE;
    return 0 == strncmp(a.data, b, a.count);
}

CHOIR_API ChoirBool
choirString_StartsWith (ChoirString a, ChoirString b)
{
    if (a.count < b.count) return CHOIR_FALSE;
    return 0 == strncmp(a.data, b.data, b.count);
}

CHOIR_API ChoirBool
choirString_StartsWithCString (ChoirString a, const char* b)
{
    size_t b_count = strlen(b);
    if (a.count < b_count) return CHOIR_FALSE;
    return 0 == strncmp(a.data, b, b_count);
}

CHOIR_API ChoirBool
choirString_EndsWith (ChoirString a, ChoirString b)
{
    if (a.count < b.count) return CHOIR_FALSE;
    return 0 == strncmp(a.data + a.count - b.count, b.data, b.count);
}

CHOIR_API ChoirBool
choirString_EndsWithCString (ChoirString a, const char* b)
{
    size_t b_count = strlen(b);
    if (a.count < b_count) return CHOIR_FALSE;
    return 0 == strncmp(a.data + a.count - b_count, b, b_count);
}

CHOIR_API ChoirBool
choirString_Contains (ChoirString a, ChoirString b)
{
    if (a.count < b.count) return CHOIR_FALSE;
    for (size_t i = 0, n = a.count - b.count; i <= n; i++) {
        bool contains = (0 == strncmp(a.data + i, b.data, b.count));
        if (contains) return CHOIR_TRUE;
    }
    return CHOIR_FALSE;
}

CHOIR_API ChoirBool
choirString_ContainsCString (ChoirString a, const char* b)
{
    size_t b_count = strlen(b);
    if (a.count < b_count) return CHOIR_FALSE;
    for (size_t i = 0, n = a.count - b_count; i <= n; i++) {
        bool contains = (0 == strncmp(a.data + i, b, b_count));
        if (contains) return CHOIR_TRUE;
    }
    return CHOIR_FALSE;
}

CHOIR_API size_t
choirString_IndexOf (ChoirString string, char c)
{
    const char* where = memchr(string.data, c, string.count);
    if (where == NULL) return CHOIR_STR_SLICE_MAX;
    choirAssert(where >= string.data);
    choirAssert(where < string.data + string.count);
    return where - string.data;
}

static void*
_choir_memrchr (const void* buffer, int value, size_t count)
{
    for (size_t i = count - 1; i < count; i++) {
        int c = ((const char*) buffer)[i];
        if (value == c) return (void*) buffer + i;
    }
    return nullptr;
}

CHOIR_API size_t
choirString_LastIndexOf (ChoirString string, char c)
{
    const char* where = _choir_memrchr(string.data, c, string.count);
    if (where == nullptr) return CHOIR_STR_SLICE_MAX;
    choirAssert(where >= string.data);
    choirAssert(where < string.data + string.count);
    return where - string.data;
}

CHOIR_API ChoirString
choirString_Slice (ChoirString string, size_t offset, size_t length)
{
    if (offset >= string.count) return CHOIR_STR_EMPTY;

    size_t max_length = string.count - offset;
    if (length > max_length) length = max_length;

    if (length == 0) return CHOIR_STR_EMPTY;

    return (ChoirString) {
        .data = string.data + offset,
        .count = length,
    };
}

CHOIR_API ChoirString
choirString_TrimRight (ChoirString string)
{
    while (string.count > 0 && isspace(string.data[string.count - 1])) {
        string.count--;
    }
    return string;
}

CHOIR_API size_t
choirString_SplitInto (ChoirString string, char c, ChoirString* pieces, size_t pieces_capacity)
{
    if (string.count == 0 || pieces == nullptr || pieces_capacity == 0) return 0;

    size_t count = 0;
    while (
        count < pieces_capacity &&
        string.count > 0 &&
        ((pieces[count] = choirString_TakeUntil(&string, c)), pieces[count].count > 0)
    ) {
        count++;
    }

    return count;
}

CHOIR_API ChoirString
choirString_TakeUntil (ChoirString* string, char c)
{
    const char* where = memchr(string->data, c, string->count);
    bool found = where != nullptr;
    if (!found) where = string->data + string->count;

    size_t count = where - string->data;
    ChoirString result = {
        .data = string->data,
        .count = count,
    };

    string->data += result.count + (size_t) found;
    string->count -= result.count + (size_t) found;

    return result;
}
