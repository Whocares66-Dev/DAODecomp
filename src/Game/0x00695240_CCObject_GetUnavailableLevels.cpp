#include "CCObject.h"
#include "AnimBase.h"

// FUNCTION: 0x00695240
unsigned int CCObject::GetUnavailableLevels()
{
    unsigned int levels = 0;
    AnimBase* a = GetAnimation();
    if (a != 0)
        levels = a->UnavailableLevels();
    return levels;
}