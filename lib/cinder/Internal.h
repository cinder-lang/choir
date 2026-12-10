#ifndef CINDER__INTERNAL_H_
#define CINDER__INTERNAL_H_


#include <stdcountof.h>
#include <stddefer.h>

#include <choir/Support.h>
#include <choir/Core.h>

#include <cinder/FrontEnd.h>

struct CinderOpaqueToken {
    CinderTokenKind kind;
    CinderTokenRef next; // for linked list of tokens
};

struct CinderOpaqueAstNode {
    CinderAstNodeKind kind;
    CinderAstNodeRef prev, next; // for linked list of nodes
};

struct CinderOpaqueAst {
    CinderAstNodeRef nodes; // all top level nodes
};


#endif /* CINDER__INTERNAL_H_*/
