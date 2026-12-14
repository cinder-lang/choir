#include <errno.h>

#include <choir/Source.h>

#include "Internal.h"

bool
_readFileText (ChoirAllocatorRef allocator, const char* file_path, ChoirString* out_text)
{
#if defined(_WIN32)
#  define ftell  _ftelli64
#endif

    if (out_text == nullptr) return false;

    errno = 0;
    FILE* f = fopen(file_path, "r");
    if (f == nullptr) return false;
    defer fclose(f);

    errno = 0;
    if (0 != fseek(f, 0, SEEK_END)) return false;

    errno = 0;
    int64_t where = ftell(f);
    if (where < 0) return false;

    errno = 0;
    if (0 != fseek(f, 0, SEEK_SET)) return false;

    size_t file_size = (size_t) where;
    size_t buffer_size = file_size + 1;

    char* buffer = choirAlloc(allocator, buffer_size);

    errno = 0;
    size_t nread = fread(buffer, 1, file_size, f);
    if (ferror(f)) return false;

    choirAssert(nread < buffer_size);
    memset(buffer + nread, 0, buffer_size - nread);
    buffer[nread] = 0; // just to be certain

    *out_text = (ChoirString) {
        .data = buffer,
        .count = nread,
    };

    errno = 0;
    return true;

    #if defined(_WIN32)
#  undef ftell
#endif
}

static ChoirString
_copyCString (ChoirAllocatorRef allocator, const char* cstring)
{
    size_t length = strlen(cstring);
    char* buffer = choirAlloc(allocator, length + 1);
    memcpy(buffer, cstring, length);
    buffer[length] = 0;
    return choirString_FromData(buffer, length);
}

CHOIR_API void
choirSource_Destroy (ChoirSourceRef source)
{
    if (source == nullptr) return;
    ChoirAllocatorRef allocator = source->allocator;
    if (allocator == nullptr) return; // was allocated with the Core library context instead, not to be manually managed.
    choirDealloc(allocator, (void*) source->name.data);
    choirDealloc(allocator, (void*) source->text.data);
    *source = (struct ChoirOpaqueSource) {};
    choirDealloc(allocator, source);
}

CHOIR_API ChoirSourceRef
choirSource_CreateFromFile (ChoirAllocatorRef allocator, const char* file_path)
{
    if (file_path == nullptr) return nullptr;
    if (allocator == nullptr) allocator = choirLibcAllocator();
    ChoirString text = {0};
    if (!_readFileText(allocator, file_path, &text)) return nullptr;
    ChoirSourceRef source = choirAlloc(allocator, sizeof(*source));
    *source = (struct ChoirOpaqueSource) {
        .allocator = allocator,
        .name = _copyCString(allocator, file_path),
        .text = text,
        .is_from_file = true,
    };
    return source;
}

CHOIR_API ChoirSourceRef
choirSource_CreateFromData (ChoirAllocatorRef allocator, const char* name, const char* text)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    ChoirSourceRef source = choirAlloc(allocator, sizeof(*source));
    *source = (struct ChoirOpaqueSource) {
        .allocator = allocator,
        .name = _copyCString(allocator, name),
        .text = _copyCString(allocator, text),
        .is_from_file = true,
    };
    return source;
}

CHOIR_API ChoirString
choirSource_GetName (ChoirSourceRef source)
{
    if (source == nullptr) return CHOIR_STR_EMPTY;
    return source->name;
}

CHOIR_API ChoirString
choirSource_GetText (ChoirSourceRef source)
{
    if (source == nullptr) return CHOIR_STR_EMPTY;
    return source->text;
}

CHOIR_API ChoirString
choirLocation_GetSpelling (ChoirLocation location)
{
    ChoirSourceRef source = location.source;
    if (source == nullptr || location.length == 0) return CHOIR_STR_EMPTY;
    return choirString_Slice(source->text, location.offset, location.length);
}

CHOIR_API ChoirLocationSeekInfo
choirLocation_SeekSource (ChoirLocation location)
{
    ChoirLocationSeekInfo info = {
        .line = 1,
        .column = 1,
    };

    const char* source_begin = location.source->text.data;
    const char* location_begin = source_begin + location.offset;
    const char* line_begin = source_begin;

    for (const char* c = source_begin; c < location_begin; c++ /* shit language kekw */) {
        if (*c == '\n') {
            info.line++;
            info.column = 1;
            line_begin = c + 1;
        } else info.column++;
    }

    // this is okay, since we guarantee the source text is NULL terminated.
    const char* line_end = strchr(line_begin, '\n');
    if (line_end == nullptr) line_end = source_begin + location.source->text.count;
    choirAssert(line_end >= line_begin);
    size_t line_length = line_end - line_begin;

    info.line_text = choirString_FromData(line_begin, line_length);
    return info;
}
