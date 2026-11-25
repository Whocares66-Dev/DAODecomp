#include "AnimModelLods.h"

// FUNCTION: 0x00A61920
bool AnimBase::SetFlaggedMeshValue(int value)
{
    AnimModelLods* l = modelLods;
    return SetMeshes28(l->currentModel, value);
}
