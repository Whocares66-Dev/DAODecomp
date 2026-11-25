// Candidate for 0x00695A60 CCObject::GetFadeTargetAlpha.

class CClientExoApp {
public:
    void* GetControlledCreature();
};

extern CClientExoApp* g_clientExoApp;

#include "CCObject.h"

// FUNCTION: 0x00695A60
float CCObject::GetFadeTargetAlpha()
{
    if (vf10() != 0) {
        if (g_clientExoApp->GetControlledCreature() == 0) {
            return 1.0f;
        }
    }
    if (visibilityTarget == 1) {
        return 1.0f;
    }
    return 0.0f;
}
