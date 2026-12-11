#include <ctype.h>
#include <inttypes.h>

#include "Internal.h"

void
_cinderDiag_UnexpectedCharacterInSource (ChoirContextRef context, CinderTokenRef tok, int32_t c)
{
    if (isprint(c)) choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "unexpected character '%c' in source", c);
    else choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "unexpected character U+%X in source", (int) c);
}

void
_cinderDiag_UnfinishedBlockComment (ChoirContextRef context, CinderTokenRef tok, uint32_t nesting)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "unfinished block comment (%" PRIu32 " unclosed block openings)", nesting);
}

/*
void
_cinderDiag_TooManyRomanDigitsInARow (ChoirContextRef context, CinderTokenRef tok, char digit_char)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "too many roman numeral digit characters '%c' in a row (max 3 except for the digit 'M')", digit_char);
}
*/

void
_cinderDiag_RomanNumeralDigitsOutOfOrder (ChoirContextRef context, CinderTokenRef tok, int32_t prev_digit, int32_t next_digit)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "roman numeral digits out of order (digit '%c' precedes digit '%c', a digit of greater value, without being in a subtractive position)", prev_digit, next_digit);
}

void
_cinderDiag_ExtraCharactersInRomanNumeral (ChoirContextRef context, CinderTokenRef tok, int32_t c)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "extra characters in roman numeral (beginning with '%c', a non-digit character)", c);
}

void
_cinderDiag_InvalidRadixForNumber (ChoirContextRef context, CinderTokenRef tok, uint64_t radix)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "invalid numeric base %" PRIu64 " (must be between 2 and 36 inclusive)", radix);
}

void
_cinderDiag_InvalidDigitInRadix (ChoirContextRef context, CinderTokenRef tok, int32_t c, uint64_t radix)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "invalid digit '%c' in base %" PRIu64, c, radix);
}

void
_cinderDiag_TrailingUnderscoreInNumber (ChoirContextRef context, CinderTokenRef tok)
{
    choirDiag_IssueAt(context, CHOIR_DIAG_ERROR, tok->location, "invalid trailing '_' in number");
}
