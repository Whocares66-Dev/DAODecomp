// Candidate for 0x007EE680 CameraControllerBase::OnZoomChanged.

#include "CameraControllerBase.h"
class TutorialControl {
public:
    void SendEvent(int eventId, void* scriptEvent);
};

#include "CCModule.h"


#include "CClientExoApp.h"




// FUNCTION: 0x007EE680
void CameraControllerBase::OnZoomChanged(float param_1)
{
    float fVar1;
    CCModule* pCVar2;

    if (zoomSetting > zoomLeast) {
        fVar1 = zoomSetting;
    } else {
        fVar1 = zoomLeast;
    }
    if (fVar1 < zoomMost) {
        if (zoomSetting > zoomLeast) {
            fVar1 = zoomSetting;
        } else {
            fVar1 = zoomLeast;
        }
    } else {
        fVar1 = zoomMost;
    }
    zoomSetting = fVar1;
    field_0x28 = 0.0f;
    if (((zoomMost == fVar1) || (param_1 > 0.0f)) &&
        (pCVar2 = g_clientExoApp->GetModule(), pCVar2 != 0) &&
        (pCVar2 = g_clientExoApp->GetModule(), pCVar2->field_0x498 != 0)) {
        pCVar2 = g_clientExoApp->GetModule();
        pCVar2->field_0x498->SendEvent(0x429, 0);
    }
    blocked = 0;
}
