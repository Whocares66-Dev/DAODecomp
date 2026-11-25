#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Graphics/IAnimatable.h"

// FUNCTION: 0x00A5CB50
bool AnimBase::HasAnimationByName(void* name, void* treeName)
{
    return modelLods->currentModel->AsAnimatable()->HasAnimationNode(*(const ECBase::ECString*)name, *(const ECBase::ECString*)treeName);
}
