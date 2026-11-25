// Candidate for 0x00695DE0 CCObject::GetModelLodLevel.

#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x00695DE0
int CCObject::GetModelLodLevel()
{
    int r = -1;
    if (animBase != 0) {
        r = animBase->ownerLodLevel;
    }
    return r;
}
