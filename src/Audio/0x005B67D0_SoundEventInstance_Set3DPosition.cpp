#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x005B67D0
void SoundEventInstance::Set3DPosition(const Math::Vector4f* position)
{
    if (content)
        content->Set3DPosition((const float *)(position));
}
