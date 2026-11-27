#include "CCSoundObject.h"

extern unsigned char DAT_00B59404;

// FUNCTION: 0x007C1F10
CCSoundObject::CCSoundObject(int objectId) : CCObject(DAT_00B59404, objectId)
{
    maxDistanceMult = 0.0f;
    eventInstance = 0;
    active = 1;
    playingAsked = 0;
    occludable = 1;
    field_0x4a4 = 0;
    inWorld = 0;
    SetVisible(true);
}
