#include "SoundEventInstance.h"
#include "CCSoundObject.h"
// Candidate for 0x007C2090 CCSoundObject::SetActive.


// FUNCTION: 0x007C2090
void CCSoundObject::SetActive(unsigned char inWorld)
{
    this->inWorld = inWorld;
    if (!inWorld) {
        Stop();
        SoundEventInstance* inst = eventInstance;
        if (inst != 0) {
            inst->~SoundEventInstance();
            ::operator delete(inst);
            eventInstance = 0;
        }
    } else {
        if (eventInstance == 0) {
            CreateEventInstance();
        }
    }
}
