// Candidate for 0x005B6630 SoundEventInstance::ApplyVolumeAndPitch. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool ApplyVolumeAndPitch();
};

// FUNCTION: 0x005B6630
bool SoundEventInstance::ApplyVolumeAndPitch()
{
    if (content == 0)
        return false;
    content->ApplyVolumeAndPitch();
}
