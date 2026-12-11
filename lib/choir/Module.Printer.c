#include <ctype.h>
#include <inttypes.h>
#include <stddefer.h>
#include <stdio.h>

#include <choir/Module.h>

#include "Internal.h"

#define CRESET  "\x1B[0m"
#define CERROR  "\x1B[31m"
#define CPUNCT  "\x1B[0m"
#define CMETA   "\x1B[90m"
#define CKEY    "\x1B[35m"
#define CTYPE   "\x1B[34m"
#define CCONST  "\x1B[33m"
#define CNAME   "\x1B[0m"
#define CTEMP   "\x1B[36m"

#define SIGIL_TEMP    "%"
#define SIGIL_TYPE    "!"
#define SIGIL_GLOBAL  "$"
#define SIGIL_FUNC    "$"
#define SIGIL_BLOCK   "."

#define C(Col)  (use_ansi_color ? C##Col : "")

typedef struct ChoirModulePrintState {
    ChoirContextRef context;
    ChoirModuleRef module;
    ChoirDString* dstring;
    bool use_ansi_color;
} ChoirModulePrintState;

static void
_printHeader (ChoirModulePrintState* state)
{
    bool use_ansi_color = state->use_ansi_color;

    choirDString_AppendFormat(
        state->dstring,
        "%s; Choir module '" CHOIR_STR_FMT "'%s\n",
        C(META),
        CHOIR_STR_ARG(state->module->name),
        C(RESET)
    );
}

static void
_printType (ChoirModulePrintState* state, ChoirTypeRef type)
{
    bool use_ansi_color = state->use_ansi_color;

    switch (type->kind) {
        default: choirDString_AppendFormat(state->dstring, "%s<?type-%d?>%s", C(ERROR), (int) type->kind, C(RESET)); break;
        case CHOIR_TYPE_VOID: choirDString_AppendFormat(state->dstring, "%svoid%s", C(TYPE), C(RESET)); break;
        case CHOIR_TYPE_POINTER: choirDString_AppendFormat(state->dstring, "%sptr%s", C(TYPE), C(RESET)); break;
        case CHOIR_TYPE_INTEGER: choirDString_AppendFormat(state->dstring, "%sint%d%s", C(TYPE), type->integer_bit_width, C(RESET)); break;
        case CHOIR_TYPE_SINGLE: choirDString_AppendFormat(state->dstring, "%sfloat32%s", C(TYPE), C(RESET)); break;
        case CHOIR_TYPE_DOUBLE: choirDString_AppendFormat(state->dstring, "%sfloat64%s", C(TYPE), C(RESET)); break;
        case CHOIR_TYPE_ARRAY: {
            _printType(state, type->array.element_type);
            choirDString_AppendFormat(state->dstring, "%s[%s%zu%s]%s", C(PUNCT), C(CONST), type->array.element_count, C(PUNCT), C(RESET));
        } break;
    }
}

static void
_printValue (ChoirModulePrintState* state, ChoirValueRef value, bool include_type)
{
    bool use_ansi_color = state->use_ansi_color;

    if (value == nullptr) {
        choirDString_AppendFormat(state->dstring, "%s<?null-value?>%s", C(ERROR), C(RESET));
        return;
    }

    if (include_type) {
        ChoirTypeRef type = choirValue_GetType(value);
        if (type != nullptr) {
            _printType(state, type);
            choirDString_AppendChar(state->dstring, ' ');
        }
    }

    switch (value->kind) {
        default: choirDString_AppendFormat(state->dstring, "%s<?value?>%s", C(ERROR), C(RESET)); break;

        case CHOIR_VALUE_CONSTANT: {
            ChoirConstantRef constant = value->constant;
            switch (constant->kind) {
                default: choirDString_AppendFormat(state->dstring, "%s<?constant?>%s", C(ERROR), C(RESET)); break;
                case CHOIR_CONSTANT_INTEGER: choirDString_AppendFormat(state->dstring, "%s%" PRIu64 "%s", C(CONST), constant->integer, C(RESET)); break;
                case CHOIR_CONSTANT_BUFFER: {
                    ChoirMemoryBufferRef buffer = constant->buffer;
                    bool is_string_data = constant->hint_is_string_data;
                    choirDString_AppendFormat(state->dstring, "%s{", C(PUNCT));
                    if (is_string_data) {
                        // choirDString_AppendFormat(state->dstring, "%s<?string-constant?>%s", C(ERROR), C(RESET));
                        const char* data_end = buffer->data + buffer->size;
                        for (const char* data = buffer->data; data < data_end; /* calculate how far to traverse within*/) {
                            if (data == buffer->data) choirDString_AppendChar(state->dstring, ' ');
                            else choirDString_AppendFormat(state->dstring, "%s, ", C(PUNCT));
                            const char* print_end = data;
                            while (print_end < data_end && isprint(*print_end)) print_end++;
                            if (data == print_end) {
                                choirDString_AppendFormat(state->dstring, "%s%d", C(CONST), *(uint8_t*) data++);
                            } else {
                                choirDString_AppendFormat(state->dstring, "%s\"%.*s\"%s", C(CONST), (int) (print_end - data), data, C(RESET));
                                data = print_end;
                            }
                        }
                    } else {
                        for (size_t i = 0; i < buffer->size; i++) {
                            if (i == 0) choirDString_AppendChar(state->dstring, ' ');
                            else choirDString_AppendFormat(state->dstring, "%s, ", C(PUNCT));
                            choirDString_AppendFormat(state->dstring, "%s%d", C(CONST), ((uint8_t*) buffer->data)[i]);
                        }
                    }
                    choirDString_AppendFormat(state->dstring, " %s}%s", C(PUNCT), C(RESET));
                } break;
            }
        } break;

        case CHOIR_VALUE_GLOBAL: {
            ChoirString name = choirValue_GetName(value);
            choirDString_AppendFormat(state->dstring, "%s%s" CHOIR_STR_FMT "%s", C(NAME), SIGIL_GLOBAL, CHOIR_STR_ARG(name), C(RESET));
        } break;

        case CHOIR_VALUE_FUNCTION: {
            ChoirString name = choirValue_GetName(value);
            choirDString_AppendFormat(state->dstring, "%s%s" CHOIR_STR_FMT "%s", C(NAME), SIGIL_FUNC, CHOIR_STR_ARG(name), C(RESET));
        } break;

        case CHOIR_VALUE_RESULT: {
            ChoirString name = choirValue_GetName(value);
            choirDString_AppendFormat(state->dstring, "%s%s" CHOIR_STR_FMT "%s", C(TEMP), SIGIL_TEMP, CHOIR_STR_ARG(name), C(RESET));
        } break;
    }
}

static void
_printInst (ChoirModulePrintState* state, ChoirInstructionRef inst)
{
    bool use_ansi_color = state->use_ansi_color;

    choirDString_AppendCString(state->dstring, "    ");

    if (inst->result_count > 0) {
        for (size_t i = 0; i < inst->result_count; i++) {
            if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
            choirDString_AppendFormat(state->dstring, "%s%s" CHOIR_STR_FMT "%s", C(TEMP), SIGIL_TEMP, CHOIR_STR_ARG(inst->result_names[i]), C(RESET));
        }

        choirDString_AppendFormat(state->dstring, " %s=%s ", C(PUNCT), C(RESET));
    }

    switch (inst->kind) {
        default: choirDString_AppendFormat(state->dstring, "%s<?inst-%d?>", C(ERROR), (int) inst->kind); break;

        case CHOIR_INST_RETURN_VOID: choirDString_AppendFormat(state->dstring, "%sret %svoid", C(KEY), C(TYPE)); break;

        case CHOIR_INST_RETURN: {
            choirDString_AppendFormat(state->dstring, "%sret ", C(KEY));
            for (size_t i = 0; i < inst->_return.count; i++) {
                if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
                ChoirValueRef value = inst->_return.values[i];
                _printValue(state, value, true);
            }
        } break;

        case CHOIR_INST_CALL: {
            choirDString_AppendFormat(state->dstring, "%scall ", C(KEY));

            if (inst->result_count > 1) choirDString_AppendFormat(state->dstring, "%s(", C(PUNCT));
            for (size_t i = 0; i < inst->result_count; i++) {
                if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
                _printType(state, inst->result_types[i]);
            }
            if (inst->result_count == 1) choirDString_AppendChar(state->dstring, ' ');
            else if (inst->result_count > 1) choirDString_AppendFormat(state->dstring, "%s) ", C(PUNCT));

            ChoirValueRef callee = inst->call.callee;
            _printValue(state, callee, false);

            choirDString_AppendFormat(state->dstring, "%s(", C(PUNCT));
            for (size_t i = 0; i < inst->call.argument_count; i++) {
                if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
                _printValue(state, inst->call.arguments[i], true);
            }
            choirDString_AppendFormat(state->dstring, "%s)", C(PUNCT));
        } break;
    }

    choirDString_AppendFormat(state->dstring, "%s\n", C(RESET));
}

static void
_printBlock (ChoirModulePrintState* state, ChoirFunctionRef function, ChoirBlockRef block)
{
    bool use_ansi_color = state->use_ansi_color;

    choirDString_AppendFormat(
        state->dstring,
        "%s%s" CHOIR_STR_FMT "",
        C(NAME),
        SIGIL_BLOCK,
        CHOIR_STR_ARG(block->name)
    );

    size_t parameter_count = block->parameter_count;
    if (parameter_count > 0) {
        choirAssert(block->parameter_names != nullptr);
        choirDString_AppendFormat(state->dstring, "%s(", C(PUNCT));
        for (size_t i = 0; i < parameter_count; i++) {
            if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
            _printType(state, block->parameter_types[i]);
            choirDString_AppendFormat(state->dstring, " %s%s" CHOIR_STR_FMT "%s", C(TEMP), SIGIL_TEMP, CHOIR_STR_ARG(block->parameter_names[i]), C(RESET));
        }
        choirDString_AppendFormat(state->dstring, "%s)", C(PUNCT));
    }

    choirDString_AppendFormat(state->dstring, "%s:%s\n", C(PUNCT), C(RESET));

    for (ChoirInstructionRef inst = block->head; inst != nullptr; inst = inst->next) {
        _printInst(state, inst);
    }
}

static void
_printGlobal (ChoirModulePrintState* state, ChoirGlobalRef global)
{
    bool use_ansi_color = state->use_ansi_color;

    ChoirTypeRef type = global->underlying_type;

    choirDString_AppendFormat(
        state->dstring,
        "%sglobal %s%s" CHOIR_STR_FMT " ",
        C(KEY),
        C(NAME),
        SIGIL_FUNC,
        CHOIR_STR_ARG(global->name)
    );

    _printType(state, type);

    if (global->initializer != nullptr) {
        choirDString_AppendFormat(state->dstring, "%s = ", C(PUNCT));
        _printValue(state, global->initializer, false);
        choirDString_AppendFormat(state->dstring, "%s", C(RESET));
    } else {
        choirDString_AppendFormat(state->dstring, "%s;%s", C(PUNCT), C(RESET));
    }

    choirDString_AppendFormat(state->dstring, "%s\n", C(RESET));
}

static void
_printFunction (ChoirModulePrintState* state, ChoirFunctionRef function)
{
    bool use_ansi_color = state->use_ansi_color;

    ChoirTypeRef type = function->type;

    choirDString_AppendFormat(
        state->dstring,
        "%sfunction %s%s" CHOIR_STR_FMT "%s(",
        C(KEY),
        C(NAME),
        SIGIL_FUNC,
        CHOIR_STR_ARG(function->name),
        C(PUNCT)
    );

    size_t parameter_count = type->function.parameter_count;
    size_t return_count = type->function.return_count;

    choirAssert(function->parameter_count == type->function.parameter_count);

    if (parameter_count > 0) {
        choirAssert(function->parameter_names != nullptr);
        for (size_t i = 0; i < parameter_count; i++) {
            if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
            _printType(state, type->function.parameter_types[i]);
            if (function->head != nullptr) {
                choirDString_AppendFormat(state->dstring, " %s%s" CHOIR_STR_FMT "%s", C(TEMP), SIGIL_TEMP, CHOIR_STR_ARG(function->parameter_names[i]), C(RESET));
            }
        }
    }

    choirDString_AppendFormat(state->dstring, "%s)", C(PUNCT));

    if (return_count > 0) {
        if (return_count == 1) {
            choirDString_AppendCString(state->dstring, " -> ");
        } else {
            choirDString_AppendCString(state->dstring, " -> (");
        }

        for (size_t i = 0; i < return_count; i++) {
            if (i > 0) choirDString_AppendFormat(state->dstring, "%s, %s", C(PUNCT), C(RESET));
            _printType(state, type->function.return_types[i]);
        }

        if (return_count > 1) {
            choirDString_AppendFormat(state->dstring, "%s)", C(PUNCT));
        }
    }

    if (function->head == nullptr) {
        choirDString_AppendFormat(state->dstring, "%s;%s\n", C(PUNCT), C(RESET));
        return;
    }

    choirDString_AppendFormat(state->dstring, " %s{%s\n", C(PUNCT), C(RESET));

    for (ChoirBlockRef block = function->head; block != nullptr; block = block->next) {
        _printBlock(state, function, block);
    }

    choirDString_AppendFormat(state->dstring, "%s}%s\n", C(PUNCT), C(RESET));
}

CHOIR_API size_t
choirModule_PrintInto (ChoirModuleRef module, ChoirDString* dstring, bool use_ansi_color)
{
    if (module == nullptr) return 0;

    ChoirContextRef context = module->context;
    choirAssert(context != nullptr);

    ChoirModulePrintState state = {
        .context = context,
        .module = module,
        .dstring = dstring,
        .use_ansi_color = use_ansi_color,
    };

    size_t begin_count = dstring->count;

    _printHeader(&state);

    for (size_t i = 0; i < module->globals.count; i++) {
        choirDString_AppendChar(dstring, '\n');
        ChoirGlobalRef global = module->globals.data[i];
        _printGlobal(&state, global);
    }

    for (size_t i = 0; i < module->functions.count; i++) {
        choirDString_AppendChar(dstring, '\n');
        ChoirFunctionRef function = module->functions.data[i];
        _printFunction(&state, function);
    }

    return dstring->count - begin_count;
}

CHOIR_API void
choirModule_Dump (ChoirModuleRef module, bool use_ansi_color)
{
    ChoirDString buffer = {0};
    defer choirDa_Dealloc(&buffer);
    choirModule_PrintInto(module, &buffer, use_ansi_color);
    fprintf(stderr, CHOIR_STR_FMT, CHOIR_STR_ARG(buffer));
    fflush(stderr);
}
