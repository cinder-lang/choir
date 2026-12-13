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

    /*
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
    */

    return dstring->count - begin_count;
}
