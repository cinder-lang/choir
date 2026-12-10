#include <cinder/Driver.h>

#include "Internal.h"

CINDER_API int
cinderDriver_Main (int argc, char** argv)
{
    ChoirContextRef context = choirContext_Create(nullptr);
    return 0;
}
