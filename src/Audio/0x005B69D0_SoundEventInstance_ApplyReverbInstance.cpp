// Candidate for 0x005B69D0 SoundEventInstance::ApplyReverbInstance.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

#include "SoundEventInstance.h"

// FUNCTION: 0x005B69D0
bool SoundEventInstance::ApplyReverbInstance()
{
    if (content != 0)
        return content->ApplyReverbInstance();
    return false;
}
