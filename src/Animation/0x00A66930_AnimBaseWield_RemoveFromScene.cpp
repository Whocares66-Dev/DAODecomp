// Candidate for 0x00A66930 AnimBaseWield::RemoveFromScene. Check: python tools/daocheck.py <this file>

#include "AnimBaseWield.h"
#include "AnimBase.h"



// FUNCTION: 0x00A66930
void AnimBaseWield::RemoveFromScene()
{
    RemoveWeaponsFromScene();
    AnimBase::RemoveFromScene();
}
