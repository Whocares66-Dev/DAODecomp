// Candidate for 0x00694E70 CCObject::HasAnimation.

#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x00694E70
bool CCObject::HasAnimation(int id)
{
    bool result = false;
    if (animBase != 0) {
        result = animBase->GetNodeById(id) != 0;
    }
    return result;
}
