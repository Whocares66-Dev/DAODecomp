// Candidate for 0x005B6A60 SoundEventInstance::GetEventProperties.

#include "EclipsePrivate/CContent.h"

struct EventPropertyBlock {
    int v[0x14];
};

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    EventPropertyBlock* cachedProperties;
    bool GetEventProperties(void* out, bool fromEvent);
};

// FUNCTION: 0x005B6A60
bool SoundEventInstance::GetEventProperties(void* out, bool fromEvent)
{
    if (content != 0) {
        if (!fromEvent && cachedProperties != 0) {
            *(EventPropertyBlock*)out = *cachedProperties;
            return true;
        }
        return content->GetEventProperties(static_cast<int*>(out), !fromEvent);
    }
    return false;
}
