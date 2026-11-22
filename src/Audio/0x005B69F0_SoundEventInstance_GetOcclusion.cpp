// Candidate for 0x005B69F0 SoundEventInstance::GetOcclusion.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void GetOcclusion(float* a, float* b);
};

// FUNCTION: 0x005B69F0
void SoundEventInstance::GetOcclusion(float* a, float* b)
{
    if (content)
        content->GetOcclusion(a, b);
}
