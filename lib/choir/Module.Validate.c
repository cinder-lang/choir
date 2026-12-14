#include <stdarg.h>

#include <choir/Module.h>

#include "Internal.h"

CHOIR_API size_t
choirModule_GetValidationErrorCount (ChoirModuleRef module)
{
    if (module == 0) return 0;
    return module->validation_errors.count;
}

CHOIR_API const char*
choirModule_GetValidationError (ChoirModuleRef module, size_t error_index)
{
    if (module == 0) return nullptr;
    if (error_index >= module->validation_errors.count) return nullptr;
    return module->validation_errors.data[error_index].data; // will be null terminated
}

static void
_choirModule_AddValidationError (ChoirModuleRef module, const char* format, ...)
{
    va_list v;
    va_start(v);
    int nprint = vsnprintf(nullptr, 0, format, v);
    va_end(v);

    char* buffer = choirArena_Alloc(module->validation_arena, (size_t) nprint + 1);

    va_start(v);
    (void) vsnprintf(buffer, (size_t) nprint + 1, format, v);
    va_end(v);

    buffer[nprint] = 0;

    ChoirString message = choirString_FromData(buffer, (size_t) nprint);
    choirDa_Push(&module->validation_errors, message);
}

static void
_choirModule_ValidateGlobal (ChoirModuleRef module, ChoirGlobalRef global)
{
    choirAssert(global != nullptr);

    if (global->underlying_type == nullptr) {
        _choirModule_AddValidationError(module, "global '" CHOIR_STR_FMT "' has no type", CHOIR_STR_ARG(global->name));
    } else if (global->underlying_type->kind == CHOIR_TYPE_VOID) {
        _choirModule_AddValidationError(module, "global '" CHOIR_STR_FMT "' has 'void' type ('void' is only valid as a function return type)", CHOIR_STR_ARG(global->name));
    }
}

static void
_choirModule_ValidateInstruction (ChoirModuleRef module, ChoirFunctionRef function, ChoirBlockRef block, ChoirInstructionRef inst, size_t inst_index)
{
    choirAssert(inst != nullptr);

    switch (inst->kind) {
        default: {
        } break;

        case CHOIR_INST_INVALID: {
            _choirModule_AddValidationError(module, "instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' has invalid opcode", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
        } break;

        case CHOIR_INST_RETURN_VOID: {
            if (inst->next != nullptr) {
                _choirModule_AddValidationError(module, "return instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' is not the last instruction in its block", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
            }

            if (function->type->function.return_count == 0) {
                // this is already reported as invalid in the function, so we probably leave it out of validation here yeah?
            } else if (function->type->function.return_count > 1) {
                _choirModule_AddValidationError(module, "return instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' does not match the function return type", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
            } else {
                ChoirTypeRef return_type = function->type->function.return_types[0];
                // if it's null, it was already reported as an error and we should probably leave this be.
                if (return_type != nullptr && return_type->kind != CHOIR_TYPE_VOID) {
                    _choirModule_AddValidationError(module, "return instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' does not match the function return type", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
                }
            }
        } break;

        case CHOIR_INST_RETURN: {
            if (inst->next != nullptr) {
                _choirModule_AddValidationError(module, "return instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' is not the last instruction in its block", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
            }

            if (function->type->function.return_count == 0) {
                // this is already reported as invalid in the function, so we probably leave it out of validation here yeah?
            } else if (function->type->function.return_count != inst->_return.count) {
                _choirModule_AddValidationError(module, "return instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' does not match the function return type", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
            } else {
                for (size_t i = 0, count = inst->_return.count; i < count; i++) {
                    ChoirTypeRef result_type = choirValue_GetType(inst->_return.values[i]);
                    ChoirTypeRef return_type = function->type->function.return_types[i];
                    if (!choirType_Equals(result_type, return_type)) {
                        _choirModule_AddValidationError(module, "return instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' does not match the function return type", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
                        break;
                    }
                }
            }
        } break;

        case CHOIR_INST_CALL: {
            ChoirValueRef callee = inst->call.callee;
            if (callee == nullptr) {
                _choirModule_AddValidationError(module, "call instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' has no callee", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
            } if (callee->kind == CHOIR_VALUE_FUNCTION) {
                // TODO(local): compare argument values to parameter types
            } else {
                _choirModule_AddValidationError(module, "call instruction at index %zu in block '" CHOIR_STR_FMT "' in function '" CHOIR_STR_FMT "' has non-function callee (other callee kinds are not currently supported)", inst_index, CHOIR_STR_ARG(block->name), CHOIR_STR_ARG(function->name));
            }
        } break;
    }
}

static void
_choirModule_ValidateBlock (ChoirModuleRef module, ChoirFunctionRef function, ChoirBlockRef block)
{
    choirAssert(block != nullptr);

    size_t inst_index = 0;
    for (ChoirInstructionRef inst = block->head; inst != nullptr; inst = inst->next) {
        _choirModule_ValidateInstruction(module, function, block, inst, inst_index++);
    }
}

static void
_choirModule_ValidateFunction (ChoirModuleRef module, ChoirFunctionRef function)
{
    choirAssert(function != nullptr);

    if (function->type == nullptr) {
        _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has no type", CHOIR_STR_ARG(function->name));
    } else if (function->type->kind != CHOIR_TYPE_FUNCTION) {
        _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has non-function type", CHOIR_STR_ARG(function->name));
    } else {
        ChoirTypeRef type_function = function->type;

        if (type_function->function.return_count == 0) {
            _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has no return type (should at least return 'void')", CHOIR_STR_ARG(function->name));
        } else if (type_function->function.return_count > 0) {
            for (size_t i = 0, return_count = type_function->function.return_count; i < return_count; i++) {
                ChoirTypeRef return_type = type_function->function.return_types[i];
                if (return_type == nullptr) {
                    _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has null return type at index %zu", CHOIR_STR_ARG(function->name), i);
                } else if (return_type->kind == CHOIR_TYPE_VOID) {
                    _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has 'void' return type at index %zu ('void' can only appear as the sole return type)", CHOIR_STR_ARG(function->name), i);
                }
            }
        }

        for (size_t i = 0, parameter_count = type_function->function.parameter_count; i < parameter_count; i++) {
            ChoirTypeRef parameter_type = type_function->function.parameter_types[i];
            if (parameter_type == nullptr) {
                _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has null parameter type at index %zu", CHOIR_STR_ARG(function->name), i);
            } else if (parameter_type->kind == CHOIR_TYPE_VOID) {
                _choirModule_AddValidationError(module, "function '" CHOIR_STR_FMT "' has 'void' parameter type at index %zu ('void' can only appear as the sole return type)", CHOIR_STR_ARG(function->name), i);
            }
        }

        for (ChoirBlockRef block = function->head; block != nullptr; block = block->next) {
            _choirModule_ValidateBlock(module, function, block);
        }
    }
}

CHOIR_API bool
choirModule_Validate (ChoirModuleRef module)
{
    if (module == nullptr) return false;

    if (module->validation_arena == nullptr) {
        module->validation_arena = choirArena_Create(module->context->allocator, 4 * 1024);
    } else {
        choirArena_Reset(module->validation_arena);
    }

    module->validation_errors.count = 0;

    ChoirGlobals globals = module->globals;
    for (size_t i = 0, count = globals.count; i < count; i++) {
        ChoirGlobalRef global = globals.data[i];
        _choirModule_ValidateGlobal(module, global);
    }

    ChoirFunctions functions = module->functions;
    for (size_t i = 0, count = functions.count; i < count; i++) {
        ChoirFunctionRef function = functions.data[i];
        _choirModule_ValidateFunction(module, function);
    }

    return module->validation_errors.count == 0;
}
