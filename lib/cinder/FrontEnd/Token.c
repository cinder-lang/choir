#include <cinder/Token.h>

#include "Internal.h"


CINDER_API const char*
cinderTokenKind_GetId (CinderTokenKind kind)
{
    switch (kind) {
        default: return "<invalid>";
#define CINDER_TOKEN(Id)  case CINDER_TOKEN_##Id: return #Id;
#include <cinder/TokenKindX.h>
    }
}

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
