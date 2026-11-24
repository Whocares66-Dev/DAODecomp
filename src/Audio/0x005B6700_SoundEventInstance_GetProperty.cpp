#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"

// FUNCTION: 0x005B6700
bool SoundEventInstance::GetProperty(ECBase::ECString* name, void* out)
{
    if (content != 0)
        return content->GetProperty(name, out);
    return false;
}
