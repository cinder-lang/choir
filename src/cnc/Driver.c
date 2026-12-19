#include <stdio.h>

#include <cinder/Driver.h>

#include "../lib/cinder/Internal.h"

#define SHIFT()  (argc <= 0 ? CHOIR_STR_EMPTY : (argc--, choirString(*argv++)))

typedef enum CinderDriverCommand {
    CINDER_CMD_COMPILE,
    // CINDER_CMD_HELP,
    // CINDER_CMD_VERSION,
    // CINDER_CMD_BUILD,
    // CINDER_CMD_CLEAN,
    // CINDER_CMD_TEST,
    // CINDER_CMD_RUN,
    // CINDER_CMD_INIT,
    // CINDER_CMD_PROJECT,
} CinderDriverCommand;

typedef enum CinderInputKind {
    CINDER_INPUT_INFER,
    CINDER_INPUT_CINDER_SOURCE,
    CINDER_INPUT_CINDER_HEADER,
    CINDER_INPUT_CINDER_MODULE_OBJECT,
    CINDER_INPUT_CINDER_MODULE_ARCHIVE,
    CINDER_INPUT_CINDER_MODULE_DYNAMIC,
    CINDER_INPUT_SYSTEM_OBJECT,
    CINDER_INPUT_SYSTEM_ARCHIVE,
    CINDER_INPUT_SYSTEM_DYNAMIC,
    CINDER_INPUT_CHOIR_SOURCE,
    CINDER_INPUT_CHOIR_BINARY,
    CINDER_INPUT_C_SOURCE,
    CINDER_INPUT_C_HEADER,
    CINDER_INPUT_C_PREPROCESSED_SOURCE,
} CinderInputKind;

typedef struct CinderDriverOptions {
    ChoirString invoked_as;
    CinderDriverCommand command;

    uint32_t help_level : 2;
    bool show_version : 1;
    bool quiet : 1;
    uint32_t verbosity : 2;
    bool hash3 : 1;

    ChoirString output;
} CinderDriverOptions;

static bool
_cinderDriver_ParseOptions (CinderCompilerRef compiler, int argc, char** argv, CinderDriverOptions* options)
{
    ChoirDiagnosticEngineRef diag = compiler->diag;

    options->invoked_as = SHIFT();
    if (argc == 0) return true;

    bool skip_opts = false;
    bool has_errors = false;

    CinderInputKind current_input_kind = CINDER_INPUT_INFER;

    /*
    ChoirString cmd = choirString(*argv);
    if (choirString_EqualsCString(cmd, "help")) {
        options->command = CINDER_CMD_HELP;
    } else if (choirString_EqualsCString(cmd, "version")) {
        options->command = CINDER_CMD_VERSION;
    } else if (choirString_EqualsCString(cmd, "compile")) {
        options->command = CINDER_CMD_COMPILE;
    }

    if (options->command != CINDER_CMD_NONE) {
        argc--, argv++; // shift but don't make a string.
    }
    */

    while (argc > 0) {
        ChoirString opt = SHIFT();
        if (opt.count == 0) continue;
        if (skip_opts) goto past_opts;
        if (choirString_EqualsCString(opt, "--")) {
            skip_opts = true;
        } else if (choirString_EqualsCString(opt, "-h") || choirString_EqualsCString(opt, "--help=1")) {
            options->help_level = 1;
        } else if (choirString_EqualsCString(opt, "-hh") || choirString_EqualsCString(opt, "--help") || choirString_EqualsCString(opt, "--help=2")) {
            options->help_level = 2;
        } else if (choirString_EqualsCString(opt, "--version") || choirString_EqualsCString(opt, "-V")) {
            options->show_version = true;
        } else if (choirString_EqualsCString(opt, "-v") || choirString_EqualsCString(opt, "--verbose") || choirString_EqualsCString(opt, "--verbose=1")) {
            options->verbosity = 1;
        } else if (choirString_EqualsCString(opt, "-vv") || choirString_EqualsCString(opt, "--verbose=2")) {
            options->verbosity = 2;
        } else if (choirString_EqualsCString(opt, "-vvv") || choirString_EqualsCString(opt, "--verbose=3")) {
            options->verbosity = 3;
        } else if (choirString_EqualsCString(opt, "--###") || choirString_EqualsCString(opt, "-###")) {
            options->hash3 = true;
        } else if (choirString_EqualsCString(opt, "--output") || choirString_EqualsCString(opt, "-o")) {
            ChoirString arg = options->output = SHIFT();
            if (arg.count == 0) {
                choirError(diag, "missing argument to option '" CHOIR_STR_FMT "' (command output)", CHOIR_STR_ARG(opt));
                has_errors = true;
            }
        } else {
            if (opt.data[0] == '-') {
                choirError(diag, "unrecognized option '" CHOIR_STR_FMT "'", CHOIR_STR_ARG(opt));
                has_errors = true;
                continue;
            }
        past_opts:;
            // choirDa_Push(&options->inputs, opt);
            CinderInputKind input_kind = current_input_kind;
            if (input_kind == CINDER_INPUT_INFER) {
                if (choirString_EndsWithCString(opt, ".cn")) {
                    input_kind = CINDER_INPUT_CINDER_SOURCE;
                } else if (choirString_EndsWithCString(opt, ".hn")) {
                    input_kind = CINDER_INPUT_CINDER_HEADER;
                } else if (choirString_EndsWithCString(opt, ".on")) {
                    input_kind = CINDER_INPUT_CINDER_MODULE_OBJECT;
                } else if (choirString_EndsWithCString(opt, ".an")) {
                    input_kind = CINDER_INPUT_CINDER_MODULE_ARCHIVE;
                } else if (choirString_EndsWithCString(opt, ".dn")) {
                    input_kind = CINDER_INPUT_CINDER_MODULE_DYNAMIC;
                } else if (choirString_EndsWithCString(opt, ".o") || choirString_EndsWithCString(opt, ".obj")) {
                    input_kind = CINDER_INPUT_SYSTEM_OBJECT;
                } else if (choirString_EndsWithCString(opt, ".a") || choirString_EndsWithCString(opt, ".lib")) {
                    input_kind = CINDER_INPUT_SYSTEM_ARCHIVE;
                } else if (choirString_EndsWithCString(opt, ".so") || choirString_ContainsCString(opt, ".so.") || choirString_EndsWithCString(opt, ".dll")) {
                    input_kind = CINDER_INPUT_SYSTEM_DYNAMIC;
                } else if (choirString_EndsWithCString(opt, ".ch") || choirString_EndsWithCString(opt, ".choir")) {
                    input_kind = CINDER_INPUT_CHOIR_SOURCE;
                } else if (false) {
                    // TODO(local): dunno what choir binary files will be named.
                    input_kind = CINDER_INPUT_CHOIR_BINARY;
                } else if (choirString_EndsWithCString(opt, ".c")) {
                    input_kind = CINDER_INPUT_C_SOURCE;
                } else if (choirString_EndsWithCString(opt, ".h")) {
                    input_kind = CINDER_INPUT_C_HEADER;
                } else if (choirString_EndsWithCString(opt, ".i")) {
                    input_kind = CINDER_INPUT_C_PREPROCESSED_SOURCE;
                } else {
                    size_t ext_index = choirString_LastIndexOf(opt, '.');
                    ChoirString ext = choirString_Slice(opt, ext_index, CHOIR_STR_SLICE_MAX);
                    choirError(diag, "unknown file type '" CHOIR_STR_FMT "'", CHOIR_STR_ARG(ext));
                    continue; // do nothing with it, what would we do?
                }
            }

            choirAssert(input_kind != CINDER_INPUT_INFER);
            switch (input_kind) {
                default: choirAssertF(false, "unhandled driver input kind %d", input_kind); break;

                case CINDER_INPUT_CINDER_SOURCE: {
                    cinderCompiler_AddCinderSourceFromFile(compiler, opt);
                } break;

                case CINDER_INPUT_CINDER_HEADER: {
                    cinderCompiler_AddCinderHeaderFromFile(compiler, opt);
                } break;
            }
        }
    }

    return !has_errors;
}

static void
_cinderDriver_DestroyOptions (CinderDriverOptions* opts)
{
}

static int
_cinderDriver_CompileCommand (CinderCompilerRef compiler, CinderDriverOptions options)
{
    cinderCompiler_ResolveSourceModules(compiler);

    /*
    if (options.inputs.count == 0) {
        choirError(compiler->diag, "no source files");
        return 1;
    }

    if (options.verbosity >= 2) {
        fprintf(stderr, "input source count = %zu\n", options.inputs.count);
    }

    for (size_t i = 0; i < options.inputs.count; i++) {
        ChoirString input = options.inputs.data[i]; // we know these are cstrings.
        if (options.verbosity >= 2) {
            fprintf(stderr, "  '" CHOIR_STR_FMT "':\n", CHOIR_STR_ARG(input));
        }

        ChoirSourceRef source = choirSource_CreateFromFile(&compiler->arena_allocator, input.data);
        CinderTokenRef tokens = cinderCompiler_GetTokens(compiler, source);

        if (options.verbosity >= 2) {
            fprintf(stderr, "    tokens:\n");
            for (CinderTokenRef tok = tokens; tok != nullptr; tok = tok->next) {
                const char* kind_id = cinderTokenKind_GetId(tok->kind);
                fprintf(stderr, "      %16s: [" CHOIR_STR_FMT "]\n", kind_id, CHOIR_STR_ARG(choirLocation_GetSpelling(tok->location)));
            }
        }

        // CinderModuleFragmentHeader header = cinderParser_ParseModuleFragmentHeader(parser, tokens);
        // CinderModuleFragmentRef fragment = cinderModule_AddFragment(module, header, source, tokens);
    }
    */

    return 0;
}

extern int
main (int argc, char** argv)
{
    CinderCompilerRef compiler = cinderCompiler_Create(nullptr);
    defer cinderCompiler_Destroy(compiler);

    CinderDriverOptions options = {};
    if (!_cinderDriver_ParseOptions(compiler, argc, argv, &options)) return 1;
    defer _cinderDriver_DestroyOptions(&options);

    return _cinderDriver_CompileCommand(compiler, options);
}
