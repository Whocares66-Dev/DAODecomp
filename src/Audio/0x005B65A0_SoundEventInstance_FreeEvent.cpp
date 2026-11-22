// Candidate for 0x005B65A0 SoundEventInstance::FreeEvent.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char FreeEvent();
};

// FUNCTION: 0x005B65A0
unsigned char SoundEventInstance::FreeEvent()
{
    if (content)
        return content->FreeEvent();
    return 0;
}
