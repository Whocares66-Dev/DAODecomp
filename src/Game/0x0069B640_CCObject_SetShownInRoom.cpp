// Candidate for 0x0069B640 CCObject::SetShownInRoom.

#include "CCObject.h"

// FUNCTION: 0x0069B640
void CCObject::SetShownInRoom(unsigned char on)
{
    if (shownInRoom != on) {
        shownInRoom = on;
        ApplyShownInRoomFlag();
    }
}
