// Candidate for 0x005B6580 SoundEventInstance::IsValid.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

#include "SoundEventInstance.h"

// FUNCTION: 0x005B6580
bool SoundEventInstance::IsValid()
{
    if (content != 0)
        return content->IsValid();
    return false;
}
