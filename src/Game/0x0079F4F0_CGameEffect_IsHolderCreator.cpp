#include "SEffectsHolder.h"

// FUNCTION: 0x0079F4F0
bool SEffectsHolder::IsHolderCreator(CGameEffect* effect)
{
    int c = effect->creatorId;
    return c == (int)Get();
}
