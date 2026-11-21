#include "../../include/GFxResourceKey/KeyInterface.h"

namespace ECMemory {
void __cdecl Free(void* p);
}

extern int DAT_00C1B7B0;

// From src/ThirdParty_Scaleform/0x0097AE20_FUN_0097AE20.cpp
// FUNCTION: 0x0097AE20
GFxResourceKey::KeyInterface* GFxResourceKey::KeyInterface::vfunction1(unsigned char flags) {
    this->GFxResourceKey::KeyInterface::~KeyInterface();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x00AD9220_FUN_00AD9220.cpp
// FUNCTION: 0x00AD9220
void GFxResourceKey::KeyInterface::GFxResourceKey_KeyInterface_dtor_at_c1b7b0()
{
    ((GFxResourceKey::KeyInterface*)&DAT_00C1B7B0)->GFxResourceKey::KeyInterface::~KeyInterface();
}
