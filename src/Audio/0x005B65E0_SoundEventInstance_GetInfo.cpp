// Candidate for 0x005B65E0 SoundEventInstance::GetInfo.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetInfo(float* a, int* b, int* c);
};

// FUNCTION: 0x005B65E0
bool SoundEventInstance::GetInfo(float* a, int* b, int* c)
{
    if (content == 0)
        return false;
    return content->GetInfo(a, b, c);
}
