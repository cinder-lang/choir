#ifndef CINDER__INTERNAL_H_
#define CINDER__INTERNAL_H_


#include <stdcountof.h>
#include <stddefer.h>

#include <choir/Support.h>

#include <cinder/FrontEnd.h>

typedef struct CinderSourceInput {
    ChoirSourceRef source;
    bool is_header;
    CinderModuleFragmentHeader module_header;
    CinderTokenRef tokens;
    CinderTokenRef post_header_tokens;
    CinderAstRef ast;
} CinderSourceInput;

typedef CHOIR_DA_TYPE(CinderSourceInput) CinderSourceInputs;

struct CinderOpaqueCompiler {
    ChoirAllocatorRef allocator;

    ChoirArenaRef arena;
    ChoirArenaRef string_arena;

    ChoirAllocator arena_allocator;
    ChoirAllocator string_arena_allocator;

    ChoirDiagnosticEngineRef diag;

    CinderSourceInputs cinder_source_inputs;
};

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
    ChoirLocation location;
};

struct CinderOpaqueAst {
    CinderAstNodeRef nodes; // all top level nodes (after the module header)
};

struct CinderOpaqueModuleFragment {
    CinderModuleFragmentHeader header;
    ChoirSourceRef source;
    CinderTokenRef tokens;
    CinderAstRef ast;
};

typedef CHOIR_DA_TYPE(CinderModuleFragmentRef) CinderModuleFragments;

struct CinderOpaqueModule {
    CinderCompilerRef compiler;
    CinderModuleFragments fragments;
};

CinderTokenRef              _cinderCompiler_GetTokens                 (CinderCompilerRef compiler, ChoirSourceRef source);
CinderModuleFragmentHeader  _cinderCompiler_ParseModuleFragmentHeader (CinderCompilerRef compiler, CinderTokenRef* rest, CinderTokenRef tokens);
CinderAstRef                _cinderCompiler_ParseAst                  (CinderCompilerRef compiler, CinderModuleFragmentHeader header, CinderTokenRef* rest, CinderTokenRef tokens);

void  _cinderDiag_UnexpectedCharacterInSource (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t c);
void  _cinderDiag_UnfinishedBlockComment (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, uint32_t nesting);
// void  _cinderDiag_TooManyRomanDigitsInARow (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, char digit_char);
void  _cinderDiag_RomanNumeralDigitsOutOfOrder (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t prev_digit, int32_t next_digit);
void  _cinderDiag_ExtraCharactersInRomanNumeral (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t c);
void  _cinderDiag_InvalidRadixForNumber (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, uint64_t radix);
void  _cinderDiag_InvalidDigitInRadix (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t c, uint64_t radix);
void  _cinderDiag_TrailingUnderscoreInNumber (ChoirDiagnosticEngineRef diag, CinderTokenRef tok);
void  _cinderDiag_UnfinishedStringOrChar (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, bool is_string);
void  _cinderDiag_InvalidCharCountInConstant (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, size_t char_count);
void  _cinderDiag_NoHexCharsAfterEscape (ChoirDiagnosticEngineRef diag, CinderTokenRef tok);


#endif /* CINDER__INTERNAL_H_*/
