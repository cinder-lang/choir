#ifndef CHOIR__DIAGNOSTIC_H_
#define CHOIR__DIAGNOSTIC_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

#include "Source.h"

CHOIR_HEADER_BEGIN

CHOIR_API void  choirDiag_Issue   (ChoirContextRef context, ChoirDiagnosticLevel level, const char* format, ...);
CHOIR_API void  choirDiag_IssueAt (ChoirContextRef context, ChoirDiagnosticLevel level, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirNote         (ChoirContextRef context, const char* format, ...);
CHOIR_API void  choirNoteAt       (ChoirContextRef context, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirWarning      (ChoirContextRef context, const char* format, ...);
CHOIR_API void  choirWarningAt    (ChoirContextRef context, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirError        (ChoirContextRef context, const char* format, ...);
CHOIR_API void  choirErrorAt      (ChoirContextRef context, ChoirLocation location, const char* format, ...);
CHOIR_API void  choirFatal        (ChoirContextRef context, const char* format, ...);
CHOIR_API void  choirFatalAt      (ChoirContextRef context, ChoirLocation location, const char* format, ...);

CHOIR_HEADER_END


#endif /* CHOIR__DIAGNOSTIC_H_ */
