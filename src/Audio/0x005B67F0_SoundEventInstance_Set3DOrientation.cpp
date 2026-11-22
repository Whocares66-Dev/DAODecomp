// Candidate for 0x005B67F0 SoundEventInstance::Set3DOrientation. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CContent.h"

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void Set3DOrientation(void* forward);
};

// FUNCTION: 0x005B67F0
void SoundEventInstance::Set3DOrientation(void* forward)
{
    if (content)
        content->Set3DOrientation(static_cast<const float*>(forward));
}
