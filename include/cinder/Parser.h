#ifndef CINDER__PARSER_H_
#define CINDER__PARSER_H_


#include <choir/Opaque.h>

#include "API.h"
#include "Opaque.h"
#include "Types.h"

CINDER_HEADER_BEGIN

CINDER_API CinderParserRef             cinderParser_Create                    (ChoirContextRef context);
CINDER_API void                        cinderParser_Destroy                   (CinderParserRef parser);
CINDER_API CinderModuleFragmentHeader  cinderParser_ParseModuleFragmentHeader (CinderParserRef parser, CinderTokenRef tokens);

CINDER_HEADER_END


#endif /* CINDER__PARSER_H_ */
