#include "SoundEventInstance.h"
#include "CCSoundObject.h"



// FUNCTION: 0x007C2040
void CCSoundObject::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    if (eventInstance != 0) {
        eventInstance->Set3DOrientation(&orientation);
    }
}
