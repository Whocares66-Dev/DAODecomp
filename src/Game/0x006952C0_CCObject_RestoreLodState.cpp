// Candidate for 0x006952C0 CCObject::RestoreLodState.

#include "CCObject.h"

// FUNCTION: 0x006952C0
void CCObject::RestoreLodState()
{
    SetUnavailableLevels(unk424);
    SetModelLodLevel(unk428);
    unk424 = 0;
    unk428 = 0xffffffff;
}
