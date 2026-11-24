#include "AnimModelLod.h"  // verified class header (tools/adopt.py)


class ECMemory {
public:
};

class AnimModelLods {
public:
    char pad0[0xb8];
    AnimModelLod* lodSlots[4];
    void DeleteAllLodSlots();
};

// FUNCTION: 0x00A67920
void AnimModelLods::DeleteAllLodSlots()
{
    AnimModelLod** p = lodSlots;
    unsigned int i = 4;
    do {
        AnimModelLod* m = *p;
        if (m != 0) {
            m->~AnimModelLod();
            ::operator delete(m);
        }
        *p = 0;
        p = p + 1;
        i = i - 1;
    } while (i != 0);
}
