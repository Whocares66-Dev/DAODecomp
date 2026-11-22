// Candidate for 0x005B6650 SoundEventInstance::GetLengthMs.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetLengthMs(unsigned long long* a, bool b);
};

// FUNCTION: 0x005B6650
bool SoundEventInstance::GetLengthMs(unsigned long long* a, bool b)
{
    if (content == 0)
        return false;
    return content->GetLengthMs(a, b);
}
