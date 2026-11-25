#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

#include "SoundEventInstance.h"

// FUNCTION: 0x005B6690
bool SoundEventInstance::Resume()
{
    if (content != 0) {
        notWanted = 0;
        return content->Resume();
    }
    return false;
}
