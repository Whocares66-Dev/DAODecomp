#include "AnimModelLods.h"
#include <string.h>

// FUNCTION: 0x00A68220
AnimModelLods::AnimModelLods(AnimBase* o) : owner(o), currentModel(0), pendingModel(0)
{
    ownerLodLevel = -1;
    memset(lodSlots, 0, sizeof(lodSlots));
}
