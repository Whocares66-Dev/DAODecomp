#include "SEffectsHolder.h"

// FUNCTION: 0x0079F510
int SEffectsHolder::SyncPartner(CGameEffect* effect)
{
    if (!IsHolderCreator(effect))
        return effect->creatorId;
    return effect->GetObject(1);
}
