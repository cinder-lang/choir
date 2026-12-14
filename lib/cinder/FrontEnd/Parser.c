#include <cinder/Compiler.h>

#include "Internal.h"

CINDER_API CinderModuleFragmentHeader
cinderCompiler_ParseModuleFragmentHeader (CinderCompilerRef compiler, CinderTokenRef tokens)
{
    return (CinderModuleFragmentHeader) {};
}

CINDER_API CinderAstRef
cinderCompiler_ParseAst (CinderCompilerRef compiler, CinderModuleFragmentHeader header, CinderTokenRef tokens)
{
    return nullptr;
}
