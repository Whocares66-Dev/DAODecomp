#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
#include "SoundEventInstance.h"

// FUNCTION: 0x005B6670
bool SoundEventInstance::Pause()
{
    if (content != 0) {
        notWanted = 1;
        return content->Pause();
    }
    return false;
}
