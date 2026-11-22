// Candidate for 0x005B6560 SoundEventInstance::IsPlaying.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool IsPlaying(bool arg);
};

// FUNCTION: 0x005B6560
bool SoundEventInstance::IsPlaying(bool arg)
{
    if (content != 0)
        return content->IsPlaying(arg);
    return false;
}
