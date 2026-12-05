// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/TitleParametersImpl.h"

void FUN_0042E130();

// Forwards five arguments to the lazily initialized Fesl object.
// From src/ThirdParty_Fesl/0x0042ECA0_FUN_0042ECA0.cpp
// FUNCTION: 0x0042ECA0
Fesl::TitleParametersImpl *FUN_0042ECA0(const char *sku, const char *version, const char *clientString, int port,
                                        int environment)
{
    if (DAT_00C1DA08 == 0)
    {
        FUN_0042E130();
    }
    Fesl::TitleParametersImpl *object = DAT_00C1DA08;
    object->Init(sku, version, clientString, port, environment);
    return object;
}
