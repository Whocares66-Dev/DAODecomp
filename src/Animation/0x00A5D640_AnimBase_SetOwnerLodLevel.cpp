#include "AnimModelLods.h"

#include "AnimBase.h"


// FUNCTION: 0x00A5D640
void AnimBase::SetOwnerLodLevel(int level)
{
    ownerLodLevel = level;
    if (modelLods != 0) {
        modelLods->ownerLodLevel = level;
    }
}
