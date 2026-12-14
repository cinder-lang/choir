#ifndef CHOIR__CONTEXT_H_
#define CHOIR__CONTEXT_H_


#include "API.h"
#include "Enums.h"
#include "Opaque.h"

#include "String.h"

CHOIR_HEADER_BEGIN

CHOIR_API ChoirContextRef    choirContext_Create          (ChoirAllocatorRef allocator);
CHOIR_API void               choirContext_Destroy         (ChoirContextRef context);
CHOIR_API ChoirDiagnosticEngineRef  choirContext_GetDiagnosticEngine (ChoirContextRef context);
CHOIR_API ChoirAllocatorRef  choirContext_GetAllocator    (ChoirContextRef context);
CHOIR_API ChoirArenaRef      choirContext_GetGenericArena (ChoirContextRef context);
CHOIR_API ChoirArenaRef      choirContext_GetHandleArena  (ChoirContextRef context);
CHOIR_API ChoirString        choirContext_InternString    (ChoirContextRef context, const char* string);

CHOIR_HEADER_END


#endif /* CHOIR__CONTEXT_H_ */
