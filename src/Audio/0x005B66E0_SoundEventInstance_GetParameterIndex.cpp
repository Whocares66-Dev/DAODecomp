// Candidate for 0x005B66E0 SoundEventInstance::GetParameterIndex. Check: python tools/daocheck.py <this file>

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    int GetParameterIndex(void* name);
};

// FUNCTION: 0x005B66E0
int SoundEventInstance::GetParameterIndex(void* name)
{
    if (content != 0)
        return content->GetParameterIndex(name);
    return -1;
}
