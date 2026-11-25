#include "AnimBase.h"


// FUNCTION: 0x00A60220
void AnimBase::SetCurrentAnimationByName(void* name, float speed, float blend, float startOffset, void* treeName, bool startRootMotion)
{
    SetCurrentAnimation(0, speed, blend, startOffset, name, treeName, startRootMotion);
}
