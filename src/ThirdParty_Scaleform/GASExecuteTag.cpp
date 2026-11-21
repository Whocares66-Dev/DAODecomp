#include "../../include/GASExecuteTag.h"

namespace ECMemory {
void Free(void*);
}

// From src/ThirdParty_Scaleform/0x009100C0_FUN_009100C0.cpp
// FUNCTION: 0x009100C0
void GASExecuteTag::FUN_009100C0(void* p, int unused)
{
    NoOp_4(p);
}

// From src/ThirdParty_Scaleform/0x009100D0_FUN_009100D0.cpp
// FUNCTION: 0x009100D0
void GASExecuteTag::vfunction9(unsigned* output)
{
    output[0] = 0xffffffff;
    output[1] = 0x40000;
}

// From src/ThirdParty_Scaleform/0x009102D0_FUN_009102D0.cpp
// FUNCTION: 0x009102D0
GASExecuteTag* GASExecuteTag::DeletingDestructor(unsigned char flags) {
    this->GASExecuteTag::~GASExecuteTag();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
