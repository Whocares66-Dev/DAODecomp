// Candidate for 0x005B6780 SoundEventInstance::Set3DVelocity.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void Set3DVelocity(const float* velocity);
};

// FUNCTION: 0x005B6780
void SoundEventInstance::Set3DVelocity(const float* velocity)
{
    if (content)
        content->Set3DVelocity(velocity);
}
