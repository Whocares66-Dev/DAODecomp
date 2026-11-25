#include "CCObject.h"

// FUNCTION: 0x006952A0
void CCObject::SaveLodState()
{
    unk424 = GetUnavailableLevels();
    unk428 = GetModelLodLevel();
}