#include "SoundEventInstance.h"
#include "EclipsePrivate/CContent.h"

// FUNCTION: 0x005B6860
bool SoundEventInstance::GetEventPath(ECBase::ECString* outName)
{
    if (content != 0) {
        *outName = content->eventPath;
        ECBase::ECString soundDef;
        int idx = -1;
        content->GetSoundDefIndex(&idx, soundDef);
        if (idx >= 0) {
            idx = (int)outName->find_last_of(L"/", 0xffffffff);
            if (idx > 0) {
                *outName = outName->Left(idx + 1) + soundDef;
            }
        }
        return true;
    }
    return false;
}
