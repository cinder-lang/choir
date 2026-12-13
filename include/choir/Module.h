#ifndef CHOIR__MODULE_H_
#define CHOIR__MODULE_H_


#include "API.h"
#include "Opaque.h"

#include "String.h"

CHOIR_HEADER_BEGIN

CHOIR_API ChoirModuleRef    choirModule_Create                  (ChoirContextRef context, const char* name);
CHOIR_API size_t            choirModule_PrintInto               (ChoirModuleRef module, ChoirDString* dstring, bool use_ansi_color);
CHOIR_API size_t            choirModule_PrintCSourceInto        (ChoirModuleRef module, ChoirDString* dstring);
CHOIR_API void              choirModule_Dump                    (ChoirModuleRef module, bool use_ansi_color);
CHOIR_API bool              choirModule_Validate                (ChoirModuleRef module);
CHOIR_API size_t            choirModule_GetValidationErrorCount (ChoirModuleRef module);
CHOIR_API const char*       choirModule_GetValidationError      (ChoirModuleRef module, size_t error_index);

CHOIR_API ChoirFunctionRef  choirModule_GetFunction             (ChoirModuleRef module, const char* name, ChoirTypeRef type);
CHOIR_API ChoirGlobalRef    choirModule_GetGlobal               (ChoirModuleRef module, const char* name, ChoirTypeRef type);
CHOIR_API ChoirGlobalRef    choirModule_GetGlobalStringConstant (ChoirModuleRef module, const char* name, const char* string);

CHOIR_HEADER_END


#endif /* CHOIR__MODULE_H_ */
