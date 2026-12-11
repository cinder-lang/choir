#include <choir/Global.h>

#include "Internal.h"

CHOIR_API void
choirGlobal_SetInitializer (ChoirGlobalRef global, ChoirValueRef initializer)
{
    if (global == nullptr) return;
    global->initializer = initializer;
}
