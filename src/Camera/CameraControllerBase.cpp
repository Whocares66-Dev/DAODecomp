#include "CameraControllerBase.h"
#include "Input.h"
#include "CameraRig.h"
#include "Math/Vector3.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include <list>
#include <math.h>

class Input;

class TutorialControl
{
public:
    void SendEvent(int eventId, void* scriptEvent);
};

class GameObject
{
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void* GetHandle();
};

extern CClientExoApp* g_clientExoApp;

namespace Angle
{
float Wrap(float angle, float lo, float hi);
}

extern double DAT_00B10808;

extern float DAT_00AF2670;

extern double DAT_00AF14C0;

// From src/Camera/0x007EDB60_CameraControllerBase_AddWheelZoomIn.cpp

// FUNCTION: 0x007EDB60
void CameraControllerBase::AddWheelZoomIn()
{
    int code = 0x17;
    if (!Input::Get()->IsDown(&code)) {
        wheelNotches++;
    }
}

// From src/Camera/0x007EDB90_CameraControllerBase_AddWheelZoomOut.cpp
// FUNCTION: 0x007EDB90
void CameraControllerBase::AddWheelZoomOut()
{
    int key = 0x17;
    if (!Input::Get()->IsDown(&key)) {
        wheelNotches = wheelNotches - 1;
    }
}

// From src/Camera/0x007EDBC0_CameraControllerBase_ClearWheelAccumulator.cpp
// FUNCTION: 0x007EDBC0
void CameraControllerBase::ClearWheelAccumulator()
{
    wheelNotches = 0;
}

// From src/Camera/0x007EDBD0_CameraControllerBase_ApplyZoomDelta.cpp
// FUNCTION: 0x007EDBD0
void CameraControllerBase::ApplyZoomDelta(float delta)
{
    if (delta == 0.0f && blocked == 0) {
        return;
    }
    float step = delta * zoomStep;
    zoomSetting = zoomSetting + step;
    OnZoomChanged(step);
}

// From src/Camera/0x007EDC10_CameraControllerBase_GetOrbitOffset.cpp
// FUNCTION: 0x007EDC10
void* CameraControllerBase::GetOrbitOffset(void* out)
{
    CameraRig* r = rig;
    Vector3::FromSpherical(out, farRadius, r->measuredYaw, r->measuredPitch);
    return out;
}

// From src/Camera/0x007EE680_CameraControllerBase_OnZoomChanged.cpp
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
    if (((zoomMost == fVar1) || (param_1 > 0.0f)) && (pCVar2 = g_clientExoApp->GetModule(), pCVar2 != 0)
        && (pCVar2 = g_clientExoApp->GetModule(), pCVar2->field_0x498 != 0)) {
        pCVar2 = g_clientExoApp->GetModule();
        pCVar2->field_0x498->SendEvent(0x429, 0);
    }
    blocked = 0;
}

// From src/Camera/0x007EE7D0_CameraControllerBase_GetNormalizedZoom.cpp
// FUNCTION: 0x007EE7D0
float CameraControllerBase::GetNormalizedZoom()
{
    return NormalizeZoom(zoomSetting);
}

// From src/Camera/0x007EE810_CameraControllerBase_FindCreature.cpp
// FUNCTION: 0x007EE810
void* CameraControllerBase::FindCreature(unsigned int id)
{
    GameObject* obj = (GameObject*)(g_clientExoApp->GetGameObjectById(id));
    if (obj != 0) {
        return obj->GetHandle();
    }
    return 0;
}

// From src/Camera/0x007EE880_CameraControllerBase_TurnBehind.cpp
// FUNCTION: 0x007EE880
void CameraControllerBase::TurnBehind(unsigned int id)
{
    void* c = FindCreature(id);
    if (c != 0) {
        float yaw
            = Angle::Wrap((float)(Vector3::ToAngle(*(Vector3*)((char*)c + 0x130)) + DAT_00B10808), 0.0f, DAT_00AF2670);
        rig->SetYaw((float)(yaw * DAT_00AF14C0));
    }
}

// From src/Camera/0x007EE980_CameraControllerBase_SyncZoomToScene.cpp
// FUNCTION: 0x007EE980
void CameraControllerBase::SyncZoomToScene()
{
    rig->SetZoom(GetNormalizedZoom());
}

// From src/Camera/0x007EE9A0_CameraControllerBase_ResetBehind.cpp
// FUNCTION: 0x007EE9A0
void CameraControllerBase::ResetBehind()
{
    TurnBehind(targetId);
}

// From src/Camera/0x007EEA40_CameraControllerBase_CameraControllerBase.cpp
// FUNCTION: 0x007EEA40
CameraControllerBase::~CameraControllerBase() { }

// From src/Camera/0x007EE750_CameraControllerBase_GetZoomRange.cpp
// FUNCTION: 0x007EE750
float CameraControllerBase::GetZoomRange()
{
    float a = fabsf(zoomLeast);
    return a + fabsf(zoomMost);
}
