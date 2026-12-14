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
