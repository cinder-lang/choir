#ifndef CINDER__LEXER_H_
#define CINDER__LEXER_H_


#include <choir/Opaque.h>

#include "API.h"
#include "Enums.h"
#include "Opaque.h"

#include "Token.h"

CINDER_HEADER_BEGIN

CINDER_API CinderLexerRef  cinderLexer_Create    (ChoirContextRef context);
CINDER_API void            cinderLexer_Destroy   (CinderLexerRef lexer);
CINDER_API CinderTokenRef  cinderLexer_GetTokens (CinderLexerRef lexer, ChoirSourceRef source);

CINDER_HEADER_END


#endif /* CINDER__LEXER_H_ */
