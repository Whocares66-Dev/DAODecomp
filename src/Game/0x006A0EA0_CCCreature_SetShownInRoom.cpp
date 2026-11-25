#include "CCCreature.h"

// FUNCTION: 0x006A0EA0
void CCCreature::SetShownInRoom(unsigned char on)
{
    if (on != shownInRoom) {
        CCObject::SetShownInRoom(on);
        if (on) {
            timeSinceFullUpdate = -1.0f;
        }
    }
}