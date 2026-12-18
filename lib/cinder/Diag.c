#include <ctype.h>
#include <inttypes.h>

#include "Internal.h"

void
_cinderDiag_UnexpectedCharacterInSource (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t c)
{
    if (isprint(c)) choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "unexpected character '%c' in source", c);
    else choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "unexpected character U+%X in source", (int) c);
}

void
_cinderDiag_UnfinishedBlockComment (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, uint32_t nesting)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "unfinished block comment (%" PRIu32 " unclosed block openings)", nesting);
}

/*
void
_cinderDiag_TooManyRomanDigitsInARow (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, char digit_char)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "too many roman numeral digit characters '%c' in a row (max 3 except for the digit 'M')", digit_char);
}
*/

void
_cinderDiag_RomanNumeralDigitsOutOfOrder (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t prev_digit, int32_t next_digit)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "roman numeral digits out of order (digit '%c' precedes digit '%c', a digit of greater value, without being in a subtractive position)", prev_digit, next_digit);
}

void
_cinderDiag_ExtraCharactersInRomanNumeral (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t c)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "extra characters in roman numeral (beginning with '%c', a non-digit character)", c);
}

void
_cinderDiag_InvalidRadixForNumber (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, uint64_t radix)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "invalid numeric base %" PRIu64 " (must be between 2 and 36 inclusive)", radix);
}

void
_cinderDiag_InvalidDigitInRadix (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, int32_t c, uint64_t radix)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "invalid digit '%c' in base %" PRIu64, c, radix);
}

void
_cinderDiag_TrailingUnderscoreInNumber (ChoirDiagnosticEngineRef diag, CinderTokenRef tok)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "invalid trailing '_' in number");
}

void
_cinderDiag_UnfinishedStringOrChar (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, bool is_string)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "unfinished %s constant", is_string ? "string" : "character");
}

void
_cinderDiag_InvalidCharCountInConstant (ChoirDiagnosticEngineRef diag, CinderTokenRef tok, size_t char_count)
{
    if (char_count == 0) {
        choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "empty character constant");
    } else {
        choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "multi-character character constant");
    }
}

void
_cinderDiag_NoHexCharsAfterEscape (ChoirDiagnosticEngineRef diag, CinderTokenRef tok)
{
    choirDiag_IssueAt(diag, CHOIR_DIAG_ERROR, tok->location, "'\\x' used with no following hex digits");
}
