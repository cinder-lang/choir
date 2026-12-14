#ifndef CHOIR__DIAGNOSTIC_H_
#define CHOIR__DIAGNOSTIC_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

#include "Source.h"

CHOIR_HEADER_BEGIN

CHOIR_API ChoirDiagnosticEngineRef  choirDiagnosticEngine_Create  (ChoirAllocatorRef allocator);
CHOIR_API void                      choirDiagnosticEngine_Destroy (ChoirDiagnosticEngineRef diag);

CHOIR_API void  choirDiag_Issue   (ChoirDiagnosticEngineRef diag, ChoirDiagnosticLevel level, const char* format, ...);
CHOIR_API void  choirDiag_IssueAt (ChoirDiagnosticEngineRef diag, ChoirDiagnosticLevel level, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirNote         (ChoirDiagnosticEngineRef diag, const char* format, ...);
CHOIR_API void  choirNoteAt       (ChoirDiagnosticEngineRef diag, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirWarning      (ChoirDiagnosticEngineRef diag, const char* format, ...);
CHOIR_API void  choirWarningAt    (ChoirDiagnosticEngineRef diag, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirError        (ChoirDiagnosticEngineRef diag, const char* format, ...);
CHOIR_API void  choirErrorAt      (ChoirDiagnosticEngineRef diag, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirFatal        (ChoirDiagnosticEngineRef diag, const char* format, ...);
CHOIR_API void  choirFatalAt      (ChoirDiagnosticEngineRef diag, ChoirLocation location, const char* format, ...);

CHOIR_HEADER_END


#endif /* CHOIR__DIAGNOSTIC_H_ */
