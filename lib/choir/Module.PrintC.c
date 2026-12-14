#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>

#include <choir/Module.h>

#include "Internal.h"

typedef struct ChoirModulePrintState {
    ChoirContextRef context;
    ChoirModuleRef module;
    ChoirDString* dstring;
} ChoirModulePrintState;

static void
_printHeader (ChoirModulePrintState* state)
{
    choirDString_AppendFormat(state->dstring, "/* Choir module '" CHOIR_STR_FMT "' *.\n", CHOIR_STR_ARG(state->module->name));
    choirDString_AppendCString(state->dstring, "#include <stddef.h>\n#include <stdint.h>\n");
}

static void
_printType (ChoirModulePrintState* state, ChoirTypeRef type)
{
    switch (type->kind) {
        default: choirDString_AppendCString(state->dstring, "__choir_unknown_type__"); break;
        case CHOIR_TYPE_VOID: choirDString_AppendCString(state->dstring, "void"); break;
        case CHOIR_TYPE_POINTER: choirDString_AppendCString(state->dstring, "void*"); break;
        case CHOIR_TYPE_INTEGER: {
            size_t min_pow2_bit_width = choirAlign_EnsurePowerOfTwo(type->integer_bit_width);
            if (min_pow2_bit_width <= 64) {
                choirDString_AppendFormat(state->dstring, "int%zu_t", min_pow2_bit_width);
            } else if (min_pow2_bit_width == 128) {
                choirDString_AppendFormat(state->dstring, "__int128");
            } else {
                choirDString_AppendCString(state->dstring, "__choir_unsupported_integer_type__");
            }
        } break;
        case CHOIR_TYPE_ARRAY: _printType(state, type->array.element_type); break;
    }
}

static void
_printDeclaration (ChoirModulePrintState* state, ChoirString name, ChoirTypeRef type)
{
    switch (type->kind) {
        default: _printType(state, type); break;
        case CHOIR_TYPE_ARRAY: _printType(state, type->array.element_type); break;
    }

    choirDString_AppendChar(state->dstring, ' ');
    choirDString_AppendFormat(state->dstring, CHOIR_STR_FMT, CHOIR_STR_ARG(name));

    switch (type->kind) {
        default: break;
        case CHOIR_TYPE_ARRAY: choirDString_AppendFormat(state->dstring, "[%zu]", type->array.element_count); break;
    }
}

static void
_printGlobal (ChoirModulePrintState* state, ChoirGlobalRef global)
{
    _printDeclaration(state, global->name, global->underlying_type);

    choirDString_AppendCString(state->dstring, " = ");

    ChoirValueRef init = global->initializer;
    if (init == nullptr) {
        choirDString_AppendCString(state->dstring, "{ 0 }");
    } else {
        switch (init->kind) {
            default: choirDString_AppendCString(state->dstring, "__choir_unknown_value__"); break;
            case CHOIR_VALUE_CONSTANT: {
                ChoirConstantRef constant = init->constant;
                switch (constant->kind) {
                    default: choirDString_AppendCString(state->dstring, "__choir_unknown_constant__"); break;
                    case CHOIR_CONSTANT_BUFFER: {
                        ChoirMemoryBufferRef buffer = constant->buffer;
                        bool is_string = constant->hint_is_string_data;
                        choirDString_AppendChar(state->dstring, '"');
                        for (size_t i = 0; i < buffer->size; i++) {
                            char v = ((char*) buffer->data)[i];
                            if (is_string && isprint(v)) {
                                choirDString_AppendChar(state->dstring, v);
                            } else {
                                choirDString_AppendFormat(state->dstring, "\\x%02X", v);
                            }
                        }
                        choirDString_AppendChar(state->dstring, '"');
                    } break;
                }
            } break;
        }
    }

    choirDString_AppendCString(state->dstring, ";\n");
}

CHOIR_API size_t
choirModule_PrintCSourceInto (ChoirModuleRef module, ChoirDString* dstring)
{
    if (module == nullptr) return 0;

    ChoirContextRef context = module->context;
    choirAssert(context != nullptr);

    ChoirModulePrintState state = {
        .context = context,
        .module = module,
        .dstring = dstring,
    };

    size_t begin_count = dstring->count;

    _printHeader(&state);

    for (size_t i = 0; i < module->globals.count; i++) {
        choirDString_AppendChar(dstring, '\n');
        ChoirGlobalRef global = module->globals.data[i];
        _printGlobal(&state, global);
    }

    /*
    for (size_t i = 0; i < module->functions.count; i++) {
        choirDString_AppendChar(dstring, '\n');
        ChoirFunctionRef function = module->functions.data[i];
        _printFunction(&state, function);
    }
    */

    return dstring->count - begin_count;
}
