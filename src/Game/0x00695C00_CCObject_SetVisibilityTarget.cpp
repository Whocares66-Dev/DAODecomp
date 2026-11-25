// Candidate for 0x00695C00 CCObject::SetVisibilityTarget.

#include "CCObject.h"

// FUNCTION: 0x00695C00
void CCObject::SetVisibilityTarget(unsigned char visible)
{
    if (this == 0 || visibilityLock != 1) {
        visibilityTarget = visible;
    }
}
