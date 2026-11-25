#include "AnimModelLods.h"
// FUNCTION: 0x00A67AB0
int AnimModelLods::GetOwnerLodLevel()
{
    int result = 3;
    int lod = owner->ownerLodLevel;
    if (lod != -1) {
        result = lod;
    }
    return result;
}
