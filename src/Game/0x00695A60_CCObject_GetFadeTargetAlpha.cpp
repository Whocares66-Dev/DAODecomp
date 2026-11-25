// Candidate for 0x00695A60 CCObject::GetFadeTargetAlpha.

#include "CClientExoApp.h"



#include "CCObject.h"

// FUNCTION: 0x00695A60
float CCObject::GetFadeTargetAlpha()
{
    if (GetCreature() != 0) {
        if (g_clientExoApp->GetControlledCreature() == 0) {
            return 1.0f;
        }
    }
    if (visibilityTarget == 1) {
        return 1.0f;
    }
    return 0.0f;
}
