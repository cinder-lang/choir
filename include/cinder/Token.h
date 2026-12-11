#ifndef CINDER__TOKEN_H_
#define CINDER__TOKEN_H_


#include <choir/Types.h>

#include <cinder/API.h>
#include <cinder/Enums.h>
#include <cinder/Opaque.h>

CINDER_HEADER_BEGIN

CINDER_API const char*      cinderTokenKind_GetId (CinderTokenKind kind);
CINDER_API CinderTokenKind  cinderToken_GetKind   (CinderTokenRef token);
CINDER_API CinderTokenRef   cinderToken_GetNext   (CinderTokenRef token);

CINDER_HEADER_END


#endif /* CINDER__TOKEN_H_ */
