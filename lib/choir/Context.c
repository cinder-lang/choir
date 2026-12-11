#include <choir/Context.h>

#include "Internal.h"

CHOIR_API ChoirContextRef
choirContext_Create (ChoirAllocatorRef allocator)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    ChoirContextRef context = choirAlloc(allocator, sizeof(*context));
    context->allocator = allocator;
    context->handle_arena = choirArena_Create(allocator, 16 * 1024);
    context->generic_arena = choirArena_Create(allocator, 4 * 1024);
    context->handle_arena_allocator = choirArena_AsAllocator(context->handle_arena);
    context->generic_arena_allocator = choirArena_AsAllocator(context->generic_arena);
    context->interned_strings.allocator = allocator;
    context->temp_names.allocator = allocator;
    context->modules.allocator = allocator;
    context->diag_use_color = true;
    context->diag_loc_format = CHOIR_DIAG_LOC_COLON_LINE_COLUMN;
    return context;
}

CHOIR_API void
choirContext_Destroy (ChoirContextRef context)
{
    if (context == nullptr) return;
    ChoirAllocatorRef allocator = context->allocator;
    for (size_t i = 0; i < context->modules.count; i++) {
        _choirModule_Deinit(context->modules.data[i]);
    }
    choirArena_Destroy(context->handle_arena);
    choirArena_Destroy(context->generic_arena);
    choirDa_Dealloc(&context->interned_strings);
    choirDa_Dealloc(&context->temp_names);
    choirDa_Dealloc(&context->modules);
    *context = (struct ChoirOpaqueContext) {};
    choirDealloc(allocator, context);
}

CHOIR_API ChoirAllocatorRef
choirContext_GetAllocator (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    return context->allocator;
}

CHOIR_API ChoirArenaRef
choirContext_GetGenericArena (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    return context->generic_arena;
}

CHOIR_API ChoirArenaRef
choirContext_GetHandleArena (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    return context->handle_arena;
}

CHOIR_API ChoirString
choirContext_InternString (ChoirContextRef context, const char* string)
{
    if (context == nullptr || string == nullptr) return CHOIR_STR_EMPTY;
    size_t string_length = strlen(string);
    if (string_length == 0) return CHOIR_STR_EMPTY;
    ChoirString string2 = choirString_FromData(string, string_length);
    for (size_t i = 0; i < context->interned_strings.count; i++) {
        ChoirString interned_string = context->interned_strings.data[i];
        if (choirString_Equals(string2, interned_string)) {
            return interned_string;
        }
    }
    choirAssert(context->generic_arena != nullptr);
    char* data = choirArena_Alloc(context->generic_arena, string_length + 1);
    memcpy(data, string, string_length);
    data[string_length] = 0; // just in case
    ChoirString new_string = choirString_FromData(data, string_length);
    choirDa_Push(&context->interned_strings, new_string);
    return new_string;
}
