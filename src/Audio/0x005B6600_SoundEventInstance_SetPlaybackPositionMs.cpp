#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

#include "SoundEventInstance.h"

// FUNCTION: 0x005B6600
unsigned char SoundEventInstance::SetPlaybackPositionMs(unsigned long long ms)
{
    if (content == 0)
        return 0;
    return content->SetPlaybackPositionMs(ms);
}
