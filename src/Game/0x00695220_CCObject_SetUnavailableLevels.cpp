#include "CCObject.h"
#include "AnimBase.h"

// FUNCTION: 0x00695220
void CCObject::SetUnavailableLevels(unsigned int mask)
{
    AnimBase* a = GetAnimation();
    if (a != 0) {
        a->SetUnavailableLevels(mask);
    }
}