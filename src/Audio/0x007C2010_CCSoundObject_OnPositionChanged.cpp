#include "SoundEventInstance.h"
#include "CCSoundObject.h"



// FUNCTION: 0x007C2010
void CCSoundObject::OnPositionChanged(void* position, int flag)
{
    CCObject::OnPositionChanged(position, flag);
    if (eventInstance != 0) {
        eventInstance->Set3DPosition(&this->position);
    }
}
