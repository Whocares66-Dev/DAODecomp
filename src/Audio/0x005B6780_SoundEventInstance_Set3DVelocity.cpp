// Candidate for 0x005B6780 SoundEventInstance::Set3DVelocity.

#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x005B6780
void SoundEventInstance::Set3DVelocity(const Math::Vector4f* velocity)
{
    if (content)
        content->Set3DVelocity((const float *)(velocity));
}
