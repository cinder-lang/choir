#ifndef CINDER__COMPILER_H_
#define CINDER__COMPILER_H_


#include "API.h"
#include "Opaque.h"
#include "Types.h"

#include <choir/Opaque.h>

CINDER_HEADER_BEGIN

CINDER_API CinderCompilerRef        cinderCompiler_Create                  (ChoirAllocatorRef allocator);
CINDER_API void                     cinderCompiler_Destroy                 (CinderCompilerRef compiler);
CINDER_API ChoirDiagnosticEngineRef cinderCompiler_GetDiagnosticEngine     (CinderCompilerRef compiler);
CINDER_API ChoirBool                cinderCompiler_AddCinderSource         (CinderCompilerRef compiler, ChoirSourceRef source);
CINDER_API ChoirBool                cinderCompiler_AddCinderSourceFromFile (CinderCompilerRef compiler, ChoirString file_path);
CINDER_API ChoirBool                cinderCompiler_AddCinderHeader         (CinderCompilerRef compiler, ChoirSourceRef source);
CINDER_API ChoirBool                cinderCompiler_AddCinderHeaderFromFile (CinderCompilerRef compiler, ChoirString file_path);
CINDER_API ChoirBool                cinderCompiler_ResolveSourceModules    (CinderCompilerRef compiler);

CINDER_HEADER_END


#endif /* CINDER__COMPILER_H_ */
