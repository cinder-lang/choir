#ifndef CINDER__MODULE_H_
#define CINDER__MODULE_H_


#include <choir/Opaque.h>
#include <choir/String.h>

#include "API.h"
#include "Opaque.h"
#include "Types.h"

CINDER_HEADER_BEGIN

CINDER_API CinderModuleRef             cinderModule_Create      (ChoirContextRef context);
CINDER_API void                        cinderModule_Destroy     (CinderModuleRef module);

CINDER_API CinderModuleFragmentRef     cinderModule_AddFragment       (CinderModuleRef module, CinderModuleFragmentHeader header, ChoirSourceRef source, CinderTokenRef tokens);
CINDER_API CinderModuleFragmentHeader  cinderModuleFragment_GetHeader (CinderModuleFragmentRef fragment);
CINDER_API ChoirSourceRef              cinderModuleFragment_GetSource (CinderModuleFragmentRef fragment);
CINDER_API CinderTokenRef              cinderModuleFragment_GetTokens (CinderModuleFragmentRef fragment);

CINDER_HEADER_END


#endif /* CINDER__MODULE_H_ */
