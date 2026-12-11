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
    ChoirLocation location;
    union {
        uint64_t const_integer;
        double const_floating;
        ChoirString const_string;
        uint32_t const_char;
    };
};

struct CinderOpaqueAstNode {
    CinderAstNodeKind kind;
    CinderAstNodeRef prev, next; // for linked list of nodes
};

struct CinderOpaqueAst {
    CinderAstNodeRef nodes; // all top level nodes
};

struct CinderOpaqueLexer {
    ChoirAllocatorRef allocator;
    ChoirContextRef context;
    ChoirSourceRef source;
    const char* source_begin;
};

struct CinderOpaqueModuleFragment {
    CinderModuleFragmentHeader header;
    ChoirSourceRef source;
    CinderTokenRef tokens;
};

typedef CHOIR_DA_TYPE(CinderModuleFragmentRef) CinderModuleFragments;

struct CinderOpaqueModule {
    ChoirAllocatorRef allocator;
    ChoirContextRef context;
    CinderModuleFragments fragments;
};


void  _cinderDiag_UnexpectedCharacterInSource   (ChoirContextRef context, CinderTokenRef tok, int32_t c);
void  _cinderDiag_UnfinishedBlockComment        (ChoirContextRef context, CinderTokenRef tok, uint32_t nesting);
// void  _cinderDiag_TooManyRomanDigitsInARow      (ChoirContextRef context, CinderTokenRef tok, char digit_char);
void  _cinderDiag_RomanNumeralDigitsOutOfOrder  (ChoirContextRef context, CinderTokenRef tok, int32_t prev_digit, int32_t next_digit);
void  _cinderDiag_ExtraCharactersInRomanNumeral (ChoirContextRef context, CinderTokenRef tok, int32_t c);
void  _cinderDiag_InvalidRadixForNumber         (ChoirContextRef context, CinderTokenRef tok, uint64_t radix);
void  _cinderDiag_InvalidDigitInRadix           (ChoirContextRef context, CinderTokenRef tok, int32_t c, uint64_t radix);
void  _cinderDiag_TrailingUnderscoreInNumber    (ChoirContextRef context, CinderTokenRef tok);


#endif /* CINDER__INTERNAL_H_*/
