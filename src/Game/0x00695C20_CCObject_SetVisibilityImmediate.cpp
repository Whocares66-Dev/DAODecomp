#include "CCObject.h"

// FUNCTION: 0x00695C20
void CCObject::SetVisibilityImmediate(unsigned char visible)
{
    if (this == 0 || visibilityLock != 1) {
        visibilityState = visible;
        float alpha;
        if (visible == 1) {
            visibilityTarget = 1;
            alpha = GetFadeTargetAlpha();
        } else {
            visibilityTarget = 0;
            alpha = GetFadeTargetAlpha();
        }
        SetFade(alpha, fadeFlag);
    }
}
