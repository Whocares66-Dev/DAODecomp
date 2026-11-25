// Candidate for 0x00695080 CCObject::ApplyFade.

#include "AnimBase.h"

#include "CCObject.h"

// FUNCTION: 0x00695080
bool CCObject::ApplyFade(bool force)
{
    bool result = false;
    AnimBase* ab = animBase;
    if (ab != 0) {
        float a = fadeScale * fadeValue;
        if (force || a != 1.0f || fadeScale != unk19C ||
            (a == 1.0f && unk194 != 1.0f) || fadeFlag != unk1A5) {
            result = ab->SetOpacity(a, fadeFlag);
            unk194 = fadeValue;
            unk1A5 = fadeFlag;
            unk19C = fadeScale;
        }
    }
    return result;
}
