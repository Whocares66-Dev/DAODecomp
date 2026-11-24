#include "../../include/LookAt/AimInfo.h"

namespace ECMemory {
}

// From src/Animation/0x006C9E40_LookAt_AimInfo_AimInfo.cpp
// FUNCTION: 0x006C9E40
LookAt::AimInfo::~AimInfo()
{
    if (buffer != 0) {
        ::operator delete(buffer);
        buffer = 0;
    }
}
