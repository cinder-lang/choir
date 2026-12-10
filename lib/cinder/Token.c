#include <cinder/Token.h>

#include "Internal.h"

CINDER_API CinderTokenKind
cinderToken_GetKind (CinderTokenRef token)
{
    if (token == nullptr) return CINDER_TOKEN_INVALID;
    return token->kind;
}

CINDER_API CinderTokenRef
cinderToken_GetNext (CinderTokenRef token)
{
    if (token == nullptr) return nullptr;
    return token->next;
}
