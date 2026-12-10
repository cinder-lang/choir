#include <inttypes.h>
#include <stdarg.h>

#include <choir/Diagnostic.h>

#include "Internal.h"

#define NOLOC  (ChoirLocation) {0}

static void
_choirDiag_IssueV (ChoirContextRef context, ChoirDiagnosticLevel level, ChoirLocation location, const char* format, va_list v)
{
    if (level == CHOIR_DIAG_IGNORED) return;

    static const char* diag_names[] = {
        [CHOIR_DIAG_NOTE]    = "note",
        [CHOIR_DIAG_WARNING] = "warning",
        [CHOIR_DIAG_ERROR]   = "error",
        [CHOIR_DIAG_FATAL]   = "fatal error",
    };

    static const char* color_bright = "\x1B[97m";
    static const char* color_reset = "\x1B[0m";
    static const char* diag_colors[] = {
        [CHOIR_DIAG_NOTE]    = "\x1B[32m",
        [CHOIR_DIAG_WARNING] = "\x1B[35m",
        [CHOIR_DIAG_ERROR]   = "\x1B[31m",
        [CHOIR_DIAG_FATAL]   = "\x1B[31m",
    };

    bool use_color = context->diag_use_color;

    if (location.source != nullptr) {
        ChoirLocationSeekInfo locinfo = choirLocation_SeekSource(location);
        ChoirString source_name = location.source->name;
        if (use_color) fprintf(stderr, "%s", color_bright);
        fprintf(stderr, CHOIR_STR_FMT, CHOIR_STR_ARG(source_name));
        switch (context->diag_loc_format) {
            default: break;
            case CHOIR_DIAG_LOC_COLON_LINE:        fprintf(stderr, ":%" PRIu64, locinfo.line); break;
            case CHOIR_DIAG_LOC_COLON_LINE_COLUMN: fprintf(stderr, ":%" PRIu64 ":%" PRIu64, locinfo.line, locinfo.column); break;
            case CHOIR_DIAG_LOC_PAREN_LINE:        fprintf(stderr, "(%" PRIu64 ")", locinfo.line); break;
            case CHOIR_DIAG_LOC_PAREN_LINE_COLUMN: fprintf(stderr, "(%" PRIu64 ", %" PRIu64 ")", locinfo.line, locinfo.column); break;
            case CHOIR_DIAG_LOC_OFFSET:            fprintf(stderr, "[%zu]", location.offset); break;
            case CHOIR_DIAG_LOC_OFFSET_LENGTH:     fprintf(stderr, "[%zu, %zu]", location.offset, location.length); break;
        }
        fprintf(stderr, ": ");
        if (use_color) fprintf(stderr, "%s", color_reset);
    }

    if (use_color) fprintf(stderr, "%s", diag_colors[level]);
    fprintf(stderr, "%s", diag_names[level]);
    if (use_color) fprintf(stderr, "%s", color_reset);
    fprintf(stderr, ": ");

    vfprintf(stderr, format, v);
    fprintf(stderr, "\n");

    if (level == CHOIR_DIAG_FATAL) {
        exit(1);
    }
}

CHOIR_API void
choirDiag_Issue (ChoirContextRef context, ChoirDiagnosticLevel level, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, level, NOLOC, format, v);
    va_end(v);
}

CHOIR_API void
choirDiag_IssueAt (ChoirContextRef context, ChoirDiagnosticLevel level, ChoirLocation location, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, level, location, format, v);
    va_end(v);
}

CHOIR_API void
choirNote (ChoirContextRef context, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_NOTE, NOLOC, format, v);
    va_end(v);
}

CHOIR_API void
choirNoteAt (ChoirContextRef context, ChoirLocation location, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_NOTE, location, format, v);
    va_end(v);
}

CHOIR_API void
choirWarning (ChoirContextRef context, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_WARNING, NOLOC, format, v);
    va_end(v);
}

CHOIR_API void
choirWarningAt (ChoirContextRef context, ChoirLocation location, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_WARNING, location, format, v);
    va_end(v);
}

CHOIR_API void
choirError (ChoirContextRef context, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_ERROR, NOLOC, format, v);
    va_end(v);
}

CHOIR_API void
choirErrorAt (ChoirContextRef context, ChoirLocation location, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_ERROR, location, format, v);
    va_end(v);
}

CHOIR_API void
choirFatal (ChoirContextRef context, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_FATAL, NOLOC, format, v);
    va_end(v);
}

CHOIR_API void
choirFatalAt (ChoirContextRef context, ChoirLocation location, const char* format, ...)
{
    va_list v;
    va_start(v);
    _choirDiag_IssueV(context, CHOIR_DIAG_FATAL, location, format, v);
    va_end(v);
}
