// Candidate for 0x005B6A40 SoundEventInstance::GetEvent.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void* GetEvent();
};

// FUNCTION: 0x005B6A40
void* SoundEventInstance::GetEvent()
{
    if (content != 0)
        return reinterpret_cast<void*>(content->GetEvent());
    return 0;
}
