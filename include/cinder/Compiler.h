#ifndef CINDER__COMPILER_H_
#define CINDER__COMPILER_H_


#include "API.h"
#include "Opaque.h"
#include "Types.h"

#include <choir/Opaque.h>

CINDER_HEADER_BEGIN

CINDER_API CinderCompilerRef        cinderCompiler_Create  (ChoirAllocatorRef allocator);
CINDER_API void                     cinderCompiler_Destroy (CinderCompilerRef cinder);
CINDER_API ChoirDiagnosticEngineRef cinderCompiler_GetDiagnosticEngine (CinderCompilerRef compiler);

CINDER_API CinderTokenRef  cinderCompiler_GetTokens (CinderCompilerRef compiler, ChoirSourceRef source);
CINDER_API CinderModuleFragmentHeader  cinderCompiler_ParseModuleFragmentHeader (CinderCompilerRef compiler, CinderTokenRef* rest, CinderTokenRef tokens);
CINDER_API CinderAstRef  cinderCompiler_ParseAst (CinderCompilerRef compiler, CinderModuleFragmentHeader header, CinderTokenRef* rest, CinderTokenRef tokens);

CINDER_HEADER_END


#endif /* CINDER__COMPILER_H_ */
