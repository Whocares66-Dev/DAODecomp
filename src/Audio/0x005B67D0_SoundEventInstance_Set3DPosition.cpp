#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void Set3DPosition(const float* position);
};

// FUNCTION: 0x005B67D0
void SoundEventInstance::Set3DPosition(const float* position)
{
    if (content)
        content->Set3DPosition(position);
}
