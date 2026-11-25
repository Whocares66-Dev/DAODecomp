#include "AnimModelLods.h"
#include "AnimModelLod.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x00A67960
void AnimModelLods::ReleaseCurrentLod()
{
    AnimModelLod** p = lodSlots;
    for (int i = 0; i < 4; ++i, ++p) {
        if (*p != 0) {
            bool active = (((*p)->flags >> 1) & 1) != 0;
            if (active) {
                AnimModelLod* cur = *p;
                bool keep = (((cur->flags) >> 2) & 1) != 0;
                if (!keep) {
                    if (*p != 0) {
                        cur->~AnimModelLod();
                        ::operator delete(cur);
                    }
                    *p = 0;
                } else {
                    *(volatile unsigned int*)&cur->flags ^= 2;
                }
                return;
            }
        }
    }
}
