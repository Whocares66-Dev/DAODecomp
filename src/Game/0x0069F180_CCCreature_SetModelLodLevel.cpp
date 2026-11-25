// Candidate for 0x0069F180 CCCreature::SetModelLodLevel.

#include "CCCreature.h"

// FUNCTION: 0x0069F180
unsigned char CCCreature::SetModelLodLevel(int level)
{
    unsigned char r;
    if (unk7BC != 0)
    {
        r = 1;
    }
    else
    {
        r = CCObject::SetModelLodLevel(level);
    }
    if (r)
    {
        UpdateAILevel();
    }
    return r;
}
