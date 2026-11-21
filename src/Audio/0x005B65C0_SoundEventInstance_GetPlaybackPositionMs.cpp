// Candidate for 0x005B65C0 SoundEventInstance::GetPlaybackPositionMs. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    unsigned char GetPlaybackPositionMs(unsigned long long* position);
};

// FUNCTION: 0x005B65C0
unsigned char SoundEventInstance::GetPlaybackPositionMs(unsigned long long* position)
{
    if (content == 0)
        return 0;
    return content->GetPlaybackPositionMs(position);
}
