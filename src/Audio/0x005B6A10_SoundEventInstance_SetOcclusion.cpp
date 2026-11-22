#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void SetOcclusion(float direct, float reverb);
};

// FUNCTION: 0x005B6A10
void SoundEventInstance::SetOcclusion(float direct, float reverb)
{
    if (content != 0)
        content->SetOcclusion(direct, reverb);
}
