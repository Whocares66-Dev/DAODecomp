#include <new>
#include "../../include/GFxResource.h"

// From src/ThirdParty_Scaleform/0x0090BB60_GFxResource_Release.cpp
// FUNCTION: 0x0090BB60
void GFxResource::Release()
{
    if (InterlockedExchangeAdd(&unk4, -1) - 1 == 0) {
        if (unk8) {
            typedef void (__thiscall *Callback)(void*, GFxResource*);
            (*(Callback**)unk8)[1](unk8, this);
            unk8 = 0;
        }
        delete this;
    }
}

// From src/ThirdParty_Scaleform/0x00910080_FUN_00910080.cpp
// FUNCTION: 0x00910080
void GFxResource::vfunction2(void* out) {
    int* values = static_cast<int*>(out);
    values[0] = 0;
    values[1] = 0;
}

void ConstructGFxResource(GFxResource* p) { ::new (p) GFxResource; }

