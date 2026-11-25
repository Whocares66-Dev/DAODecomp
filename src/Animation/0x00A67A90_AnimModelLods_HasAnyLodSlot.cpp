#include "AnimModelLods.h"
// FUNCTION: 0x00A67A90
bool AnimModelLods::HasAnyLodSlot()
{
    unsigned int i = 0;
    AnimModelLod** p = lodSlots;
    do {
        if (*p != 0) {
            return true;
        }
        i = i + 1;
        p = p + 1;
    } while (i < 4);
    return false;
}
