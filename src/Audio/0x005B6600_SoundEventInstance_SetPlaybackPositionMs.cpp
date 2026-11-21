#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char SetPlaybackPositionMs(unsigned long long ms);
};

// FUNCTION: 0x005B6600
unsigned char SoundEventInstance::SetPlaybackPositionMs(unsigned long long ms)
{
    if (content == 0)
        return 0;
    return content->SetPlaybackPositionMs(ms);
}
