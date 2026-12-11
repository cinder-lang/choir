#include <cinder/Parser.h>

#include "Internal.h"

CINDER_API CinderParserRef
cinderParser_Create (ChoirContextRef context)
{
    if (context == nullptr) return nullptr;
    return nullptr;
}

CINDER_API void
cinderParser_Destroy (CinderParserRef parser)
{
    if (parser == nullptr) return;
}

CINDER_API CinderModuleFragmentHeader
cinderParser_ParseModuleFragmentHeader (CinderParserRef parser, CinderTokenRef tokens)
{
    CinderModuleFragmentHeader header = {};
    if (parser == nullptr) return header;
    return header;
}
