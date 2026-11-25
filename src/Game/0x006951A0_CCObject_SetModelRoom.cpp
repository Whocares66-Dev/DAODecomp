#include "CCObject.h"
#include "AnimBase.h"

// FUNCTION: 0x006951A0
void CCObject::SetModelRoom()
{
    if (animBase != 0) {
        animBase->ForwardModel37((unsigned int)room);
    }
}