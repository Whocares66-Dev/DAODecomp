// VC8 rejects an extern object declaration once its class is known to be abstract.
class GAllocator;
extern GAllocator DAT_00C1D430;

#include "../../include/GAllocator.h"

namespace ECMemory {
void __cdecl Free(void* p);
}

struct GLock { ~GLock(); };

extern GLock DAT_00C1D980;

// From src/ThirdParty_Scaleform/0x00419160_FUN_00419160.cpp
// FUNCTION: 0x00419160
GAllocator* GAllocator::DeletingDestructor(unsigned char flags) {
    this->GAllocator::~GAllocator();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x0041A9E0_FUN_0041A9E0.cpp
// FUNCTION: 0x0041A9E0
void* GAllocator::AllocAligned(unsigned size, unsigned alignment, unsigned offset)
{
    if (!alignment) alignment = 4;
    unsigned extra = offset + 2;
    char* p = (char*)Alloc(size + extra + alignment - 1);
    if (!p) return 0;
    char* result = (char*)(((unsigned)(p + extra) + alignment - 1) & ~(alignment - 1)) - offset;
    *(unsigned short*)(result - 2) = (unsigned short)(result - p);
    return result;
}

// From src/ThirdParty_Scaleform/0x0041AA30_FUN_0041AA30.cpp
// FUNCTION: 0x0041AA30
void GAllocator::FreeAligned(void* p)
{
    if (p)
        Free((char*)p - *(unsigned short*)((char*)p - 2));
}

// From src/ThirdParty_Scaleform/0x00AD52E0_FUN_00AD52E0.cpp
// FUNCTION: 0x00AD52E0
void GAllocator::FUN_00AD52E0() {
    DAT_00C1D980.~GLock();
    DAT_00C1D430.~GAllocator();
}

