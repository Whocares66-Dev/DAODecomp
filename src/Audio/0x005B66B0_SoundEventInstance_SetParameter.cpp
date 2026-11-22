// Candidate for 0x005B66B0 SoundEventInstance::SetParameter.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool SetParameter(void* name, float value, bool arg);
};

// FUNCTION: 0x005B66B0
bool SoundEventInstance::SetParameter(void* name, float value, bool arg)
{
    if (content != 0)
        return content->SetParameter(name, value, arg);
    return false;
}
