#include <stdlib.h>
#include <string.h>

#include <cinder/Compiler.h>

#include "Internal.h"

CINDER_API CinderCompilerRef
cinderCompiler_Create (ChoirAllocatorRef allocator)
{
    if (allocator == nullptr) allocator = choirLibcAllocator();
    CinderCompilerRef compiler = choirAlloc(allocator, sizeof(*compiler));
    compiler->allocator = allocator;
    compiler->arena = choirArena_Create(allocator, 16 * 1024);
    compiler->string_arena = choirArena_Create(allocator, 16 * 1024);
    compiler->arena_allocator = choirArena_AsAllocator(compiler->arena);
    compiler->string_arena_allocator = choirArena_AsAllocator(compiler->string_arena);
    compiler->diag = choirDiagnosticEngine_Create(allocator);
    return compiler;
}

CINDER_API void
cinderCompiler_Destroy (CinderCompilerRef compiler)
{
    if (compiler == nullptr) return;
    ChoirAllocatorRef allocator = compiler->allocator;
    choirDa_Dealloc(&compiler->cinder_source_inputs);
    choirDiagnosticEngine_Destroy(compiler->diag);
    choirArena_Destroy(compiler->arena);
    choirArena_Destroy(compiler->string_arena);
    *compiler = (struct CinderOpaqueCompiler) {};
    choirDealloc(allocator, compiler);
}

CINDER_API ChoirDiagnosticEngineRef
cinderCompiler_GetDiagnosticEngine (CinderCompilerRef compiler)
{
    if (compiler == nullptr) return nullptr;
    return compiler->diag;
}

CINDER_API ChoirBool
cinderCompiler_AddCinderSource (CinderCompilerRef compiler, ChoirSourceRef source)
{
    if (compiler == nullptr) return CHOIR_FALSE;
    CinderSourceInput input = {
        .source = source,
    };
    choirDa_Push(&compiler->cinder_source_inputs, input);
    return CHOIR_TRUE;
}

CINDER_API ChoirBool
cinderCompiler_AddCinderSourceFromFile (CinderCompilerRef compiler, ChoirString file_path)
{
    char* file_path_cstr = malloc(file_path.count + 1);
    defer free(file_path_cstr);
    (void) memcpy(file_path_cstr, file_path.data, file_path.count);
    file_path_cstr[file_path.count] = 0;

    ChoirSourceRef source = choirSource_CreateFromFile(&compiler->arena_allocator, file_path_cstr);
    return cinderCompiler_AddCinderSource(compiler, source);
}

CINDER_API ChoirBool
cinderCompiler_AddCinderHeader (CinderCompilerRef compiler, ChoirSourceRef source)
{
    if (compiler == nullptr) return CHOIR_FALSE;
    CinderSourceInput input = {
        .source = source,
        .is_header = true,
    };
    choirDa_Push(&compiler->cinder_source_inputs, input);
    return CHOIR_TRUE;
}

CINDER_API ChoirBool
cinderCompiler_AddCinderHeaderFromFile (CinderCompilerRef compiler, ChoirString file_path)
{
    char* file_path_cstr = malloc(file_path.count + 1);
    defer free(file_path_cstr);
    (void) memcpy(file_path_cstr, file_path.data, file_path.count);
    file_path_cstr[file_path.count] = 0;

    ChoirSourceRef source = choirSource_CreateFromFile(&compiler->arena_allocator, file_path_cstr);
    return cinderCompiler_AddCinderHeader(compiler, source);
}

CINDER_API ChoirBool
cinderCompiler_ResolveSourceModules (CinderCompilerRef compiler)
{
    for (size_t i = 0; i < compiler->cinder_source_inputs.count; i++) {
        CinderSourceInput input = compiler->cinder_source_inputs.data[i];
        ChoirSourceRef source = input.source;

        input.tokens = _cinderCompiler_GetTokens(compiler, source);
        input.module_header = _cinderCompiler_ParseModuleFragmentHeader(compiler, &input.post_header_tokens, input.tokens);
    }

    return CHOIR_TRUE;
}
