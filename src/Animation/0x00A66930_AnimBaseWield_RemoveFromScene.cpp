// Candidate for 0x00A66930 AnimBaseWield::RemoveFromScene. Check: python tools/daocheck.py <this file>

#include "AnimBase.h"
#include "AnimBaseWield.h"


// FUNCTION: 0x00A66930
void AnimBaseWield::RemoveFromScene()
{
    RemoveWeaponsFromScene();
    AnimBase::RemoveFromScene();
}
