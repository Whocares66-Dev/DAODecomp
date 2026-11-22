// Candidate for 0x005B6580 SoundEventInstance::IsValid.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool IsValid();
};

// FUNCTION: 0x005B6580
bool SoundEventInstance::IsValid()
{
    if (content != 0)
        return content->IsValid();
    return false;
}
