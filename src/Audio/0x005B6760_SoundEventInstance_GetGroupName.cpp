#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetGroupName(void* out);
};

// FUNCTION: 0x005B6760
bool SoundEventInstance::GetGroupName(void* out)
{
    if (content != 0)
        return content->GetGroupName(out);
    return false;
}
