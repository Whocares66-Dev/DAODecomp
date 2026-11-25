#include "AnimBase.h"

// FUNCTION: 0x00A5CA60
void AnimBase::SetRequestedLods(unsigned int mask, bool arg)
{
    requestedLodMask = mask;
    for (int i = 0; i < 4; ++i) {
        RequestModelLod(i, (mask & (1u << i)) != 0, arg);
    }
}
