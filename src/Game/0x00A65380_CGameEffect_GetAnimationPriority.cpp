#include "CGameEffect.h"

// The exe calls the getter 0x00A53690 (folded with other classes' +0x34 getters); defined here so the compiler
// knows it keeps ecx, as the exe's caller assumes.
int CGameEffect::GetAnimation() { return animation; }

// FUNCTION: 0x00A65380
int CGameEffect::GetAnimationPriority()
{
    if (durationType == 6)
        return 999;
    if (GetAnimation() == 0 && effectType >= 12)
        return 0;
    return animationPriority;
}
