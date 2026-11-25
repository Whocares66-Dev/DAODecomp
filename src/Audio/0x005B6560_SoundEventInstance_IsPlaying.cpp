// Candidate for 0x005B6560 SoundEventInstance::IsPlaying.

#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x005B6560
bool SoundEventInstance::IsPlaying(bool arg)
{
    if (content != 0)
        return content->IsPlaying(arg);
    return false;
}
