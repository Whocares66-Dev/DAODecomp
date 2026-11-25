#include "AnimModelLods.h"
#include "AnimModelLod.h"  // verified class header (tools/adopt.py)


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
