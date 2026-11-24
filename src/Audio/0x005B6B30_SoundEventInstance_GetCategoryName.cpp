#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"

// FUNCTION: 0x005B6B30
bool SoundEventInstance::GetCategoryName(ECBase::ECString& outName)
{
    if (content != 0) {
        content->GetCategoryName(outName);
        return true;
    }
    return false;
}
