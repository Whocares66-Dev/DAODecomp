#include "CCSoundObject.h"
class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
};


// FUNCTION: 0x007C1FF0
void CCSoundObject::Stop()
{
    if (eventInstance != 0) {
        playingAsked = 0;
        eventInstance->Stop(0);
    }
}
