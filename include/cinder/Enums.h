#ifndef CINDER__ENUMS_H_
#define CINDER__ENUMS_H_


typedef enum CinderTokenKind {
#define CINDER_TOKEN(Id)  CINDER_TOKEN_##Id,
#include "TokenKindX.h"
} CinderTokenKind;

typedef enum CinderAstNodeKind {
#define CINDER_AST(Id)  CINDER_AST_##Id,
#include "AstNodeKindX.h"
} CinderAstNodeKind;


#endif /* CINDER__ENUMS_H_ */
