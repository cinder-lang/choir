#ifndef CHOIR__FUNCTION_H_
#define CHOIR__FUNCTION_H_


#include "API.h"
#include "Opaque.h"

CHOIR_HEADER_BEGIN

CHOIR_API ChoirBlockRef  choirFunction_AppendBlock               (ChoirFunctionRef function, const char* name);
CHOIR_API ChoirBlockRef  choirFunction_AppendBlockWithParameters (ChoirFunctionRef function, const char* name, ChoirTypeRef* parameter_types, size_t parameter_count);

CHOIR_HEADER_END


#endif /* CHOIR__FUNCTION_H_ */
