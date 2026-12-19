#include <cinder/Compiler.h>

#include "Internal.h"

typedef struct CinderParser {
    CinderCompilerRef compiler;
    ChoirDiagnosticEngineRef diag;
} CinderParser;

static CinderAstNodeRef
_cinderAstNode_Create (CinderParser* parser, CinderAstNodeKind kind, ChoirLocation location)
{
    CinderAstNodeRef node = choirAlloc(&parser->compiler->arena_allocator, sizeof(*node));
    *node = (struct CinderOpaqueAstNode) {
        .kind = kind,
        .location = location,
    };
    return node;
}

static bool
_cinderParser_TryConsume (CinderParser* parser, CinderTokenRef* rest, CinderTokenRef tok, CinderTokenKind kind)
{
    if (tok->kind == kind) {
        *rest = tok->next;
        return true;
    }

    *rest = tok;
    return false;
}

static bool
_cinderParser_Expect (CinderParser* parser, CinderTokenRef* rest, CinderTokenRef tok, CinderTokenKind kind, const char* what)
{
    if (tok->kind == kind) {
        *rest = tok->next;
        return true;
    }

    choirDiag_IssueAt(parser->diag, CHOIR_DIAG_ERROR, tok->location, "expected %s", what);
    return false;
}

static CinderModulePath
_cinderParser_ReadModulePath (CinderParser* parser, CinderTokenRef* rest, CinderTokenRef tok)
{
    // TODO(local): this doesn't need to find the semi-colon, and it *should* return whether or not it succeeded in parsing.
    // I think.

    CinderModulePath path = { .location = tok->location };

    CinderTokenRef ident = tok;
    if (!_cinderParser_Expect(parser, &tok, tok, CINDER_TOKEN_IDENT, "an identifier")) {
        goto at_semi;
    }

    choirDa_Push(&path.pieces, ident->const_string);
    while (_cinderParser_TryConsume(parser, &tok, tok, CINDER_TOKEN_COLON_COLON)) {
        ident = tok;
        if (!_cinderParser_Expect(parser, &tok, tok, CINDER_TOKEN_IDENT, "an identifier")) {
            goto at_semi;
        }
        choirDa_Push(&path.pieces, ident->const_string);
    }

at_semi:;
    if (!_cinderParser_Expect(parser, &tok, tok, CINDER_TOKEN_SEMI, "';'")) {
        // try to find the semi?
    }

    return path;
}

static CinderModulePath
_cinderParser_ReadModuleDeclPieces (CinderParser* parser, CinderTokenRef* rest, CinderTokenRef tok)
{
    choirAssert(tok->kind == CINDER_TOKEN_MODULE);

    // CinderTokenRef module_tok = tok;
    // (void) module_tok;

    CinderModulePath path = _cinderParser_ReadModulePath(parser, &tok, tok->next);
    // _cinderParser_Expect(parser, &tok, tok, CINDER_TOKEN_SEMI, "';'");

    *rest = tok;
    return path;
}

CinderModuleFragmentHeader
_cinderCompiler_ParseModuleFragmentHeader (CinderCompilerRef compiler, CinderTokenRef* rest, CinderTokenRef tok)
{
    CinderParser parser = {
        .compiler = compiler,
        .diag = compiler->diag,
    };

    CinderModuleFragmentHeader header = {};

    if (tok->kind == CINDER_TOKEN_MODULE) {
        header.declared_module = _cinderParser_ReadModuleDeclPieces(&parser, &tok, tok);
    }

    *rest = tok;
    return header;
}

CinderAstRef
_cinderCompiler_ParseAst (CinderCompilerRef compiler, CinderModuleFragmentHeader header, CinderTokenRef* rest, CinderTokenRef tok)
{
    *rest = tok;
    return nullptr;
}
