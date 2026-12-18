#include <stdio.h>

#include <cinder/Driver.h>

#include "../lib/cinder/Internal.h"

#define SHIFT()  (argc <= 0 ? CHOIR_STR_EMPTY : (argc--, choirString(*argv++)))

typedef enum CinderDriverCommand {
    CINDER_CMD_NONE,
    CINDER_CMD_HELP,
    CINDER_CMD_VERSION,
    CINDER_CMD_COMPILE,
    // CINDER_CMD_BUILD,
    // CINDER_CMD_CLEAN,
    // CINDER_CMD_TEST,
    // CINDER_CMD_RUN,
    // CINDER_CMD_INIT,
    // CINDER_CMD_PROJECT,
} CinderDriverCommand;

typedef struct CinderDriverOptions {
    ChoirString invoked_as;
    CinderDriverCommand command;

    bool show_help : 1;
    bool show_version : 1;
    bool quiet : 1;
    uint32_t verbosity : 2;
    bool hash3 : 1;

    ChoirString output;
    ChoirStrings inputs;
} CinderDriverOptions;

static bool
_cinderDriver_ParseOptions (ChoirDiagnosticEngineRef diag, int argc, char** argv, CinderDriverOptions* options)
{
    options->invoked_as = SHIFT();
    if (argc == 0) return true;

    bool skip_opts = false;
    bool has_errors = false;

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

    while (argc > 0) {
        ChoirString opt = SHIFT();
        if (opt.count == 0) continue;
        if (skip_opts) goto past_opts;
        if (choirString_EqualsCString(opt, "--")) {
            skip_opts = true;
        } else if (choirString_EqualsCString(opt, "--help") || choirString_EqualsCString(opt, "-h") || choirString_EqualsCString(opt, "-hh")) {
            options->show_help = true;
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
            choirDa_Push(&options->inputs, opt);
        }
    }

    return !has_errors;
}

static int
_cinderDriver_CompileCommand (CinderCompilerRef compiler, CinderDriverOptions options)
{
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

    return 0;
}

extern int
main (int argc, char** argv)
{
    CinderCompilerRef compiler = cinderCompiler_Create(nullptr);
    defer cinderCompiler_Destroy(compiler);

    ChoirDiagnosticEngineRef diag = cinderCompiler_GetDiagnosticEngine(compiler);

    CinderDriverOptions options = {};
    if (!_cinderDriver_ParseOptions(diag, argc, argv, &options)) return 1;
    defer choirDa_Dealloc(&options.inputs);

    return _cinderDriver_CompileCommand(compiler, options);
}
