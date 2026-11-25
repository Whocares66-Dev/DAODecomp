// Candidate for 0x006C2520 CameraRig::SetObjectFade. Check: python tools/daocheck.py <this file>

#include "CCObject.h"


#include "CClientExoApp.h"



class CameraRig {
public:
    void SetObjectFade(float alpha, unsigned int objectId);
};

// FUNCTION: 0x006C2520
void CameraRig::SetObjectFade(float alpha, unsigned int objectId)
{
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        obj->SetFade(alpha, false);
    }
}
