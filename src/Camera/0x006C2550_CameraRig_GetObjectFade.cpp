// Candidate for 0x006C2550 CameraRig::GetObjectFade. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"
#include "CCObject.h"


#include "CClientExoApp.h"




// FUNCTION: 0x006C2550
float CameraRig::GetObjectFade(unsigned int objectId)
{
    float fade = 1.0f;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        fade = obj->GetAppliedFade();
    }
    return fade;
}
