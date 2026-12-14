#include <string.h>

#include <cinder/Compiler.h>

#include "Internal.h"

typedef struct CinderLexer {
    CinderCompilerRef compiler;
    ChoirDiagnosticEngineRef diag;
    ChoirArenaRef token_arena;
    ChoirSourceRef source;
    const char* source_begin;
} CinderLexer;

typedef enum CinderAlnumTokenClass {
    CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD,
    CINDER_ALNUM_CLASS_INTEGER,
    CINDER_ALNUM_CLASS_RADIX_INTEGER,
    CINDER_ALNUM_CLASS_FLOATING,
    CINDER_ALNUM_CLASS_RADIX_FLOATING,
} CinderAlnumTokenClass;

static void                   _cinderReadToken_RomanNumeral   (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_IdentOrKeyword (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_Integer        (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_RadixInteger   (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_Floating       (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_RadixFloating  (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_String         (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);
static void                   _cinderReadToken_Char           (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur);

static bool
_cinderIsDigit (int32_t c)
{
    return c >= '0' && c <= '9';
}

static bool
_cinderDigitValue (int32_t c, uint64_t* result)
{
    if (c >= '0' && c <= '9') { *result = c - '0'; return true; }
    if (c >= 'a' && c <= 'z') { *result = 10 + (c - 'a'); return true; }
    if (c >= 'A' && c <= 'Z') { *result = 10 + (c - 'A'); return true; }
    *result = -1;
    return false;
}

static bool
_cinderIsDigitInBase (int32_t c, uint64_t base)
{
    uint64_t value = -1;
    return _cinderDigitValue(c, &value) && value < base;
}

static bool
_cinderIsAlphaNumeric (int32_t c)
{
    static bool lookup[256] = {
        ['0'] = true,
        ['1'] = true,
        ['2'] = true,
        ['3'] = true,
        ['4'] = true,
        ['5'] = true,
        ['6'] = true,
        ['7'] = true,
        ['8'] = true,
        ['9'] = true,
        ['a'] = true,
        ['b'] = true,
        ['c'] = true,
        ['d'] = true,
        ['e'] = true,
        ['f'] = true,
        ['g'] = true,
        ['h'] = true,
        ['i'] = true,
        ['j'] = true,
        ['k'] = true,
        ['l'] = true,
        ['m'] = true,
        ['n'] = true,
        ['o'] = true,
        ['p'] = true,
        ['q'] = true,
        ['r'] = true,
        ['s'] = true,
        ['t'] = true,
        ['u'] = true,
        ['v'] = true,
        ['w'] = true,
        ['x'] = true,
        ['y'] = true,
        ['z'] = true,
        ['A'] = true,
        ['B'] = true,
        ['C'] = true,
        ['D'] = true,
        ['E'] = true,
        ['F'] = true,
        ['G'] = true,
        ['H'] = true,
        ['I'] = true,
        ['J'] = true,
        ['K'] = true,
        ['L'] = true,
        ['M'] = true,
        ['N'] = true,
        ['O'] = true,
        ['P'] = true,
        ['Q'] = true,
        ['R'] = true,
        ['S'] = true,
        ['T'] = true,
        ['U'] = true,
        ['V'] = true,
        ['W'] = true,
        ['X'] = true,
        ['Y'] = true,
        ['Z'] = true,
        ['_'] = true,
    };

    if (c >= countof(lookup)) return false;
    return lookup[c];
}

static bool
_cinderIsSpace (int32_t c)
{
    static bool lookup[256] = {
        [' '] = true,
        ['\f'] = true,
        ['\n'] = true,
        ['\r'] = true,
        ['\t'] = true,
        ['\v'] = true,
    };

    if (c >= countof(lookup)) return false;
    return lookup[c];
}

static bool
_cinderIsPunctuation (int32_t c)
{
    static bool lookup[256] = {
        ['!'] = true,
        ['%'] = true,
        ['&'] = true,
        ['('] = true,
        [')'] = true,
        ['*'] = true,
        ['+'] = true,
        [','] = true,
        ['-'] = true,
        ['.'] = true,
        ['/'] = true,
        [':'] = true,
        [';'] = true,
        ['<'] = true,
        ['='] = true,
        ['>'] = true,
        ['?'] = true,
        ['['] = true,
        [']'] = true,
        ['{'] = true,
        ['|'] = true,
        ['}'] = true,
        ['~'] = true,
    };

    if (c >= countof(lookup)) return false;
    return lookup[c];
}

static CinderAlnumTokenClass
_cinderLexer_ClassifyAlnumToken (CinderLexer* lexer, const char* cur)
{
    // if it's not a digit then it's a non-digit identifier character, which is simple enough.
    if (!_cinderIsDigit(*cur)) return CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD;

    // skip any other digits (will still possibly be a digit regardless)
    while (_cinderIsDigit(*cur)) cur++;

    // this is either a radix-specified integer or floating constant. (radix cannot contain '_', so that's specifically what we were checking for up to this point)
    if (*cur == '#') {
        cur++;
        while (*cur != 0 && (_cinderIsAlphaNumeric(*cur))) cur++;
        if (*cur == '.') return CINDER_ALNUM_CLASS_RADIX_FLOATING;
        return CINDER_ALNUM_CLASS_RADIX_INTEGER;
    }

    // otherwise, it's still up in the air what it actually is.
    // we've eaten up digits until this point, but just in case we're also going to eat up '_' surrounded by digits:

    // first, check if this is any number of '_' followed by a digit and continue looking for a number if so (otherwise it's an identifier).
    if (*cur == '_') goto check_underscores;

    // now, as long as we still have digits we'll attempt to skip nested underscores.
    while (_cinderIsDigit(*cur)) {
        cur++;
        // we always encounter a digit first
        if (*cur == '_') {
        check_underscores:;
            cur++;
            while (*cur == '_') cur++;
            // if the underscores did not precede a digit, this is an identifier.
            if (!_cinderIsDigit(*cur)) return CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD;
            // NOTE(local): we don't skip the digit here, we let the loop take over again so that '1_2_3' is still recognized as a valid digit.
        }
    }

    // if this is still a digit and a '.' is encountered, this is a floating constant (even if there's no following digit, that's an error later).
    if (*cur == '.') return CINDER_ALNUM_CLASS_FLOATING;

    // if there's an alpha (or '_', but that should already be checked above) then this is now an identifier.
    if (!_cinderIsDigit(*cur) && _cinderIsAlphaNumeric(*cur)) return CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD;

    // otherwise this should be the end of an integer.
    return CINDER_ALNUM_CLASS_INTEGER;
}

static CinderTokenRef
_cinderLexer_ReadToken (CinderLexer* lexer, const char** rest, const char* cur)
{
    const char* begin = cur;
    CinderTokenRef tok = choirArena_Alloc(lexer->token_arena, sizeof(*tok));
    tok->location.source = lexer->source;
    tok->location.length = 1;

retry:;
    begin = cur;
    tok->location.offset = cur - lexer->source_begin;
    tok->kind = CINDER_TOKEN_INVALID;

    if (*cur == 0) {
        tok->kind = CINDER_TOKEN_EOF;
        tok->location = (ChoirLocation) { lexer->source, begin - lexer->source_begin, 0 };
        return tok;
    }

    if (_cinderIsSpace(*cur)) {
        while (*cur != 0 && _cinderIsSpace(*cur)) {
            cur++;
        }
        goto retry;
    }

    if (0 == strncmp(cur, "//", 2)) {
        cur += 2;
        while (*cur != 0 && *cur != '\n') {
            cur++;
        }
        goto retry;
    }

    if (0 == strncmp(cur, "/*", 2)) {
        tok->location.length = 2;
        uint32_t nesting = 1;
        cur += 2;
        while (nesting > 0 && *cur != 0) {
            if (0 == strncmp(cur, "/*", 2)) {
                nesting++;
                cur += 2;
            } else if (0 == strncmp(cur, "*/", 2)) {
                nesting--;
                cur += 2;
            } else {
                cur++;
            }
        }
        if (nesting != 0) {
            _cinderDiag_UnfinishedBlockComment(lexer->diag, tok, nesting);
        }
        goto retry;
    }

readtok:;
    if (*cur == '"') {
        _cinderReadToken_String(lexer, tok, &cur, cur);
        goto finish;
    }

    if (*cur == '\'') {
        _cinderReadToken_Char(lexer, tok, &cur, cur);
        goto finish;
    }

    if (0 == strncmp(cur, "r#", 2) || 0 == strncmp(cur, "R#", 2) /* || 0 == strncmp(cur, "0r", 2) || 0 == strncmp(cur, "0R", 2) */) {
        cur += 2;
        _cinderReadToken_RomanNumeral(lexer, tok, &cur, cur);
        goto finish;
    }

    if (_cinderIsAlphaNumeric(*cur)) {
        CinderAlnumTokenClass tok_class = _cinderLexer_ClassifyAlnumToken(lexer, cur);
        const char* cur_check = cur;
        switch (tok_class) {
            case CINDER_ALNUM_CLASS_IDENT_OR_KEYWORD: _cinderReadToken_IdentOrKeyword(lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_INTEGER:          _cinderReadToken_Integer       (lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_RADIX_INTEGER:    _cinderReadToken_RadixInteger  (lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_FLOATING:         _cinderReadToken_Floating      (lexer, tok, &cur, cur); break;
            case CINDER_ALNUM_CLASS_RADIX_FLOATING:   _cinderReadToken_RadixFloating (lexer, tok, &cur, cur); break;
            default: choirAssertF(false, "unexpected alnum token class %d in Cinder lexer", (int) tok_class); break;
        }
        choirAssert(cur > cur_check);
        goto finish;
    }

    static struct {
        ChoirString image;
        CinderTokenKind kind;
     } punctuators[] = {
#define CINDER_TOKEN_PUNCT(Id, Image, IsUnary, IsBinary, IsAssign, IsRightAssoc, Precedence)  { CHOIR_STR_CONST(Image), CINDER_TOKEN_##Id },
#include <cinder/TokenKindX.h>
    };

    for (size_t i = 0; i < countof(punctuators); i++) {
        ChoirString image = punctuators[i].image;
        if (0 == strncmp(image.data, cur, image.count)) {
            tok->kind = punctuators[i].kind;
            cur += image.count;
            goto finish;
        }
    }

    _cinderDiag_UnexpectedCharacterInSource(lexer->diag, tok, *cur);

finish:;
    const char* end = cur;
    choirAssert(end > begin);
    tok->location.length = end - begin;

    *rest = cur;
    return tok;
}

static void
_cinderReadToken_RomanNumeral (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    static struct roman_info {
        uint64_t digit_value;
        int tier;
    } roman_digits[256] = {
        ['i'] = { .digit_value =    1, .tier = 1, },
        ['I'] = { .digit_value =    1, .tier = 1, },
        ['v'] = { .digit_value =    5, .tier = 2, },
        ['V'] = { .digit_value =    5, .tier = 2, },
        ['x'] = { .digit_value =   10, .tier = 3, },
        ['X'] = { .digit_value =   10, .tier = 3, },
        ['l'] = { .digit_value =   50, .tier = 4, },
        ['L'] = { .digit_value =   50, .tier = 4, },
        ['c'] = { .digit_value =  100, .tier = 5, },
        ['C'] = { .digit_value =  100, .tier = 5, },
        ['d'] = { .digit_value =  500, .tier = 6, },
        ['D'] = { .digit_value =  500, .tier = 6, },
        ['m'] = { .digit_value = 1000, .tier = 7, },
        ['M'] = { .digit_value = 1000, .tier = 7, },
    };

    // the tier for the 'M' digit, the maximal digit.
    // static const int max_tier = 7;

    uint64_t integer_value = 0;
    struct roman_info cur_info, next_info;

    while (*cur != 0 && (cur_info = roman_digits[(int32_t) *cur], cur_info.digit_value != 0)) {
        char digit = *cur++;
        uint64_t digit_value = cur_info.digit_value;
        int tier = cur_info.tier;

        // operate on all sequences of like digits at the same time, since we allow arbitrary runs of digits and lookahead is not feasible otherwise.
        uint64_t run_value = digit_value;
        while (*cur != 0 && roman_digits[(int32_t) *cur].digit_value == digit_value) {
            run_value += digit_value;
            cur++;
        }

        if (*cur != 0 && (next_info = roman_digits[(int32_t) *cur], next_info.digit_value != 0)) {
            char next_digit = *cur;
            int next_tier = next_info.tier;
            if ((tier == next_tier - 2 || tier == next_tier - 1) && (tier == 1 || tier == 3 || tier == 5)) {
                // if this tier is a power of ten (I, X, C) and if the next tier is within the next power of ten (I -> V or X, X -> C, M or C -> M), treat this as subtractive.
                integer_value -= run_value;
            } else if (next_tier > tier) {
                // we could potentially allow this, but it may be the most confusing of non-standard extensions to allow.
                // if the next tier is greater than the current tier and we are not in subtractive mode, the digits are out of order and this is an error.
                // for the sake of tracking potentially-intended integer values and reporting notes on the correct/standard form later, we'll still consider this additive.
                integer_value += run_value;
                _cinderDiag_RomanNumeralDigitsOutOfOrder(lexer->diag, tok, digit, next_digit);
            } else {
                // otherwise this is additive.
                integer_value += run_value;
            }
        } else {
            // if this is the last run of digits, it is additive.
            integer_value += run_value;
        }
    }

    if (*cur != 0 && _cinderIsAlphaNumeric(*cur)) {
        _cinderDiag_ExtraCharactersInRomanNumeral(lexer->diag, tok, *cur);
    }

    tok->kind = CINDER_TOKEN_CONST_INTEGER;
    tok->const_integer = integer_value;
    *rest = cur;
}

static void
_cinderReadToken_IdentOrKeyword (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    const char* begin = cur;
    while (*cur != 0 && (_cinderIsAlphaNumeric(*cur))) cur++;
    tok->kind = CINDER_TOKEN_IDENT;
    *rest = cur;

    static struct {
        ChoirString image;
        CinderTokenKind kind;
     } keywords[] = {
#define CINDER_TOKEN_KW(Id, Blank, Image)  { CHOIR_STR_CONST(Image), CINDER_TOKEN_##Id },
#include <cinder/TokenKindX.h>
    };

    for (size_t i = 0; i < countof(keywords); i++) {
        ChoirString image = keywords[i].image;
        if (0 == strncmp(image.data, begin, image.count)) {
            tok->kind = keywords[i].kind;
            return;
        }
    }
}

static void
_cinderReadToken_Integer (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    uint64_t integer_value = 0;
    while (_cinderIsDigit(*cur)) {
        uint64_t digit_value = (uint64_t) (*cur++ - '0');
        integer_value = 10 * integer_value + digit_value;
        while (*cur == '_') cur++;
    }
    tok->kind = CINDER_TOKEN_CONST_INTEGER;
    tok->const_integer = integer_value;
    *rest = cur;
}

static void
_cinderReadToken_RadixInteger (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    uint64_t radix = 0;
    while (*cur != '#') {
        choirAssertM(_cinderIsDigit(*cur), "we should have properly classified this as a radix integer but we got a nondigit in the radix");
        uint64_t digit_value = (uint64_t) (*cur++ - '0');
        radix = 10 * radix + digit_value;
    }

    if (radix < 2) {
        radix = 2;
        _cinderDiag_InvalidRadixForNumber(lexer->diag, tok, radix);
    } else if (radix > 36) {
        radix = 36;
        _cinderDiag_InvalidRadixForNumber(lexer->diag, tok, radix);
    }

    choirAssert(*cur == '#');
    cur++; // the '#'

    uint64_t integer_value = 0;
    while (_cinderIsDigitInBase(*cur, 36)) {
        if (!_cinderIsDigitInBase(*cur, radix)) {
            _cinderDiag_InvalidDigitInRadix(lexer->diag, tok, *cur, radix);
        }

        uint64_t digit_value;
        (void) _cinderDigitValue(*cur++, &digit_value);
        integer_value = radix * integer_value + digit_value;

        if (*cur == '_') {
            while (*cur == '_') cur++;
            if (!_cinderIsDigitInBase(*cur, 36)) {
                _cinderDiag_TrailingUnderscoreInNumber(lexer->diag, tok);
                break;
            }
        }
    }

    tok->kind = CINDER_TOKEN_CONST_INTEGER;
    tok->const_integer = integer_value;
    *rest = cur;
}

static void
_cinderReadToken_Floating (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    choirAssertM(false, "_cinderReadToken_Floating");
}

static void
_cinderReadToken_RadixFloating (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    choirAssertM(false, "_cinderReadToken_RadixFloating");
}

static void
_cinderReadToken_StringOrCharImpl (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    // TODO(local): accept (and handle) different storage/encoding for strings and characters

    choirAssert(*cur == '"' || *cur == '\'');
    char delim = *cur++; // skip the open quote (and store it)
    bool is_string = (delim == '"');

    ChoirDString builder = {};
    defer choirDString_Deinit(&builder);

    while (*cur != 0 && *cur != delim) {
        char c = *cur++;
        if (c == '\\') {
            if (*cur == 'a') {
                choirDString_AppendChar(&builder, 0x07);
                cur++;
            } else if (*cur == 'b') {
                choirDString_AppendChar(&builder, 0x08);
                cur++;
            } else if (*cur == 'e') {
                choirDString_AppendChar(&builder, 0x1B);
                cur++;
            } else if (*cur == 'f') {
                choirDString_AppendChar(&builder, 0x0C);
                cur++;
            } else if (*cur == 'n') {
                choirDString_AppendChar(&builder, 0x0A);
                cur++;
            } else if (*cur == 'r') {
                choirDString_AppendChar(&builder, 0x0D);
                cur++;
            } else if (*cur == 't') {
                choirDString_AppendChar(&builder, 0x09);
                cur++;
            } else if (*cur == 'v') {
                choirDString_AppendChar(&builder, 0x0B);
                cur++;
            } else if (*cur == '\'') {
                choirDString_AppendChar(&builder, 0x27);
                cur++;
            } else if (*cur == '"') {
                choirDString_AppendChar(&builder, 0x22);
                cur++;
            } else if (*cur == 'x') {
                cur++;
                uint64_t d0 = 0, d1 = 0;
                if (!_cinderDigitValue(*cur, &d0)) {
                    _cinderDiag_NoHexCharsAfterEscape(lexer->diag, tok);
                    continue;
                }
                cur++;
                if (!_cinderDigitValue(*cur, &d1)) {
                    choirDString_AppendChar(&builder, (char) d0);
                    continue;
                } else choirDString_AppendChar(&builder, (char) (d0 * 16 + d1));
            } else if (*cur == 0 || *cur == delim) {
                break; // go to the error
            }
        } else choirDString_AppendChar(&builder, c);
    }

    if (*cur == 0 || *cur != delim) { // redundant, but explicitly check for EOF
        _cinderDiag_UnfinishedStringOrChar(lexer->diag, tok, is_string);
    } else cur++; // skip the close quote

    if (is_string) {
        tok->kind = CINDER_TOKEN_CONST_STRING;
        tok->const_string = choirString_CopyData(&lexer->compiler->arena_allocator, builder.data, builder.count);
    } else {
        tok->kind = CINDER_TOKEN_CONST_CHAR;
        if (builder.count == 1) {
            tok->const_char = builder.data[0];
        } else {
            _cinderDiag_InvalidCharCountInConstant(lexer->diag, tok, builder.count);
        }
    }

    *rest = cur;
}

static void
_cinderReadToken_String (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    _cinderReadToken_StringOrCharImpl(lexer, tok, rest, cur);
}

static void
_cinderReadToken_Char (CinderLexer* lexer, CinderTokenRef tok, const char** rest, const char* cur)
{
    _cinderReadToken_StringOrCharImpl(lexer, tok, rest, cur);
}

CINDER_API CinderTokenRef
cinderCompiler_GetTokens (CinderCompilerRef compiler, ChoirSourceRef source)
{
    CinderLexer lexer = {
        .compiler = compiler,
        .diag = compiler->diag,
        .token_arena = compiler->arena,
        .source = source,
    };

    ChoirString source_text = choirSource_GetText(source);
    lexer.source_begin = source_text.data;

    struct CinderOpaqueToken head = { .kind = CINDER_TOKEN_INVALID };
    CinderTokenRef cur = &head;

    // it's hard to assert "safely", but we know the internals of Cinder guarantee (at least) one NUL terminator in source text buffers.
    // basically, we promise this is not a buffer overrun and the assert is to document that that assumption holds.
    const char* source_cur = source_text.data;
    choirAssert(source_cur[source_text.count] == 0);

    // once the token read returns an EOF, this will exit for us.
    while (cur->kind != CINDER_TOKEN_EOF) {
        const char* token_begin = source_cur;
        CinderTokenRef tok = _cinderLexer_ReadToken(&lexer, &source_cur, source_cur);
        choirAssert(tok != nullptr);
        choirAssert(tok->kind != CINDER_TOKEN_INVALID);
        if (tok->kind != CINDER_TOKEN_EOF) choirAssert(token_begin < source_cur);
        cur = cur->next = tok;
    }

    return head.next;
}
