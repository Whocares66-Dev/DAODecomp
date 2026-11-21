// Candidate for 0x005B6980 SoundEventInstance::SetPitchOffset.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {

}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void SetPitchOffset(float pitch);
};

// FUNCTION: 0x005B6980
void SoundEventInstance::SetPitchOffset(float pitch)
{
    if (content != 0)
        content->SetPitchOffset(pitch);
}
