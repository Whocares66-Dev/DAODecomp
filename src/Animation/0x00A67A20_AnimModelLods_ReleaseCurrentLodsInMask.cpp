#include "AnimModelLod.h"  // verified class header (tools/adopt.py)

__forceinline bool IsFlag1(const AnimModelLod* lod) { return ((lod->flags >> 1) & 1) != 0; }
__forceinline bool IsFlag2(const AnimModelLod* lod) { return ((lod->flags >> 2) & 1) != 0; }

class ECMemory {
public:
    static void operator_delete(void* p);
};

class AnimModelLods {
public:
    char pad0[0xb8];
    AnimModelLod* lodSlots[4];
    void ReleaseCurrentLodsInMask(unsigned int levelMask);
};

// FUNCTION: 0x00A67A20
void AnimModelLods::ReleaseCurrentLodsInMask(unsigned int levelMask)
{
    AnimModelLod** p = lodSlots;
    for (int i = 0; i < 4; ++i) {
        if ((levelMask & (1u << i)) != 0 && *p != 0 && IsFlag1(*p)) {
            goto found;
        }
        ++p;
    }
    return;
found:
    if (!IsFlag2(*p)) {
        AnimModelLod* m = *p;
        if (m != 0) {
            m->~AnimModelLod();
            ECMemory::operator_delete(m);
        }
        *p = 0;
    } else {
        (*p)->flags ^= 2;
    }
}
