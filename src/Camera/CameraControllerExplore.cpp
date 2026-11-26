#include "CameraControllerExplore.h"
#include <string>
#include "Math/Vector4f.h"
#include <windows.h>
#include "CameraControllerBase.h"
#include "ECBase/ECString.h"
#include "CameraRig.h"
#include <xmmintrin.h>
#include "CClientExoApp.h"
#include "Math/SineFade.h"
#include "Camera/VectorEase.h"
#pragma comment(linker, "/alternatename:?Advance@SineFade@@QAEXM@Z=?Advance@SineFade@Math@@QAEXM@Z")
#include "EclipseGame.h"
#include "GroupHostility.h"
#include "CCCombatData.h"
#include "CCCreature.h"

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned tag1, unsigned tag2, void* text, int zero);
};

namespace Camera {
void* __cdecl GetCurrentAreaChunkManager();
}

struct RectI {
    int left;
    int top;
    int right;
    int bottom;
};

class WorldObject;

class Vec4;

template<> std::vector<CCCreature**>::size_type std::vector<CCCreature**>::size() const;

extern CClientExoApp* g_clientExoApp;

unsigned char IsObjectOnScreen(WorldObject* object, const Vec4* offset, int marginX, int marginY);


// From src/Camera/0x0076EA90_CameraControllerExplore_SetPitchLockForView.cpp
// FUNCTION: 0x0076EA90
void CameraControllerExplore::SetPitchLockForView()
{
    static const int s_pitchLockByView[2] = { 0, 1 };
    pitchLock = s_pitchLockByView[tacticalViewFlag];
}

// From src/Camera/0x0076EC00_CameraControllerExplore_ClearPan.cpp
// FUNCTION: 0x0076EC00
void CameraControllerExplore::ClearPan()
{
    panOffset.x = 0.0f;
    panOffset.y = 0.0f;
    panOffset.z = 0.0f;
    dragPanOffset.x = 0.0f;
    dragPanOffset.y = 0.0f;
    dragPanOffset.z = 0.0f;
}

// From src/Camera/0x0076EC50_CameraControllerExplore_SendCameraTelemetry.cpp
// FUNCTION: 0x0076EC50
void CameraControllerExplore::SendCameraTelemetry()
{
    if (EclipseGame::Get() != 0) {
        if (usageCloseSeconds > 0) {
            float zoom = usageZoomSum / (float)usageCloseSeconds;
            std::wstring text;
            ECBase::ECString::Format(&text, (unsigned short*)L"%0.4f", (double)zoom);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414D45, 0x47434D44, &text, 0);
        }
        if (usageSeconds > 0) {
            float pct = ((float)usageTacticalSeconds / (float)usageSeconds) * 100.0;
            std::wstring text;
            ECBase::ECString::Format(&text, (unsigned short*)L"%1.1f", (double)pct);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414D45, 0x47435450, &text, 0);
        }
    }
    usageCloseSeconds = 0;
    usageTimer = 0.0f;
    usageTacticalSeconds = 0;
    usageZoomSum = 0.0f;
    usageSeconds = 0;
}

// From src/Camera/0x0076EF00_CameraControllerExplore_CameraControllerExplore.cpp
// FUNCTION: 0x0076EF00
CameraControllerExplore::~CameraControllerExplore() {}

// From src/Camera/0x0076EF10_CameraControllerExplore_IsTacticalView.cpp
// FUNCTION: 0x0076EF10
bool CameraControllerExplore::IsTacticalView()
{
    return tacticalViewFlag != 0;
}

// From src/Camera/0x0076EF20_CameraControllerExplore_GetModeName.cpp
// FUNCTION: 0x0076EF20
ECBase::ECString CameraControllerExplore::GetModeName()
{
    return ECBase::ECString(L"Exploration Mode");
}

// From src/Camera/0x0076EF50_CameraControllerExplore_IsTacticalCamera.cpp
// FUNCTION: 0x0076EF50
bool CameraControllerExplore::IsTacticalCamera()
{
    return tacticalViewFlag == 1;
}

// From src/Camera/0x0076F6E0_CameraControllerExplore_IsCameraAboveRoofCutoff.cpp
// FUNCTION: 0x0076F6E0
int CameraControllerExplore::IsCameraAboveRoofCutoff()
{
    __declspec(align(16)) Math::Vector4f diff;
    *(__m128*)&diff = _mm_sub_ps(*(__m128*)&rig->finalPosition, *(__m128*)&focus);
    if (diff.z > roofCutoffHeight) {
        return true;
    } else {
        return false;
    }
}

// From src/Camera/0x0076F750_CameraControllerExplore_UpdateUsageStats.cpp
// FUNCTION: 0x0076F750
void CameraControllerExplore::UpdateUsageStats(float dt)
{
    usageTimer = usageTimer + dt;
    if (usageTimer >= 1.0f) {
        usageTimer = 0.0f;
        CClientExoApp* app = g_clientExoApp;
        if (app != 0) {
            if (app->GetGameMode() == 0 || app->GetGameMode() == 1) {
                unsigned int s = usageSeconds;
                if (s < 0xffffffffu) {
                    usageSeconds = s + 1;
                    if (zoomSetting < 0.0f) {
                        usageTacticalSeconds = usageTacticalSeconds + 1;
                        return;
                    }
                    usageCloseSeconds = usageCloseSeconds + 1;
                    usageZoomSum = usageZoomSum + zoomSetting;
                }
            }
        }
    }
}

// From src/Camera/0x0076FB60_CameraControllerExplore_StepFocusEase.cpp
// FUNCTION: 0x0076FB60
void CameraControllerExplore::StepFocusEase(float dt, void* target)
{
    __m128 v = *(__m128*)((char*)target + 0x120);
    *(__m128*)&focusEase.to = v;
    focusEase.Update(dt);
    heightRamp.to = targetHeight;
    heightRamp.Advance(dt);
}

// From src/Camera/0x0076FBC0_CameraControllerExplore_ReleaseBlockedTactical.cpp
// FUNCTION: 0x0076FBC0
void CameraControllerExplore::ReleaseBlockedTactical()
{
    if (tacticalBlocked != 0) {
        if (IsTacticalViewClear(true)) {
            float z = zoomLeast;
            tacticalBlocked = 0;
            zoomSetting = z;
        }
    }
}

// From src/Camera/0x0076FD30_CameraControllerExplore_GetRoofCutoffHeight.cpp
// FUNCTION: 0x0076FD30
float CameraControllerExplore::GetRoofCutoffHeight()
{
    static const float s_roofCutoffHeights[3] = { 3.0f, 4.0f, 5.5f };
    float result = 5.5f;
    if (roomLevel != 0) {
        char* mgr = (char*)Camera::GetCurrentAreaChunkManager();
        if (mgr != 0) {
            unsigned int idx = *(unsigned int*)(mgr + 0x78);
            if (idx <= 2) {
                result = s_roofCutoffHeights[idx];
            }
        }
    }
    return result;
}

// From src/Camera/0x007709B0_CameraControllerExplore_OnTargetChanged.cpp
// FUNCTION: 0x007709B0
void CameraControllerExplore::OnTargetChanged(void* target, void* p2)
{
    if (target != 0) {
        if (tacticalViewFlag == 1) {
            *(__m128*)&panOffset = _mm_sub_ps(*(__m128*)&focus, *(__m128*)((char*)target + 0x120));
            panOffset.z = 0.0f;
        }
        else if (p2 != 0) {
            BeginFocusEase((CCObject *)(target), (CCObject *)(p2));
        }
        *(__m128*)&targetLastPosition = *(__m128*)((char*)target + 0x120);
    }
}

// From src/Camera/0x00770A10_CameraControllerExplore_IsHostileTargetInCentre.cpp
// FUNCTION: 0x00770A10
bool CameraControllerExplore::IsHostileTargetInCentre(void* leader, void* partyList)
{
    static float s_hostileInCentreMarginFraction = 0.5f;
    bool result = false;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0) {
        ECBase::ECDynArray<unsigned int> ids(0);
        ECBase::ECDynArray<CCCreature**>* party = (ECBase::ECDynArray<CCCreature**>*)partyList;
        for (unsigned int i = 0; i < party->size(); ++i) {
            CCCreature* creature = *(*party)[i]; unsigned id = creature->combatData->attackTargetId;
            if (ids.IndexOf(id) == -1) {
                ids.push_back(id);
            }
        }
        RectI rect;
        EclipseGame::Get()->GetClientRect(&rect);
        float frac = s_hostileInCentreMarginFraction;
        int marginX = (int)(rect.right * frac);
        int marginY = (int)(rect.bottom * frac);
        for (unsigned int k = 0; k < ids.InlineSize(); ++k) {
            CCCreature* creature = g_clientExoApp->GetCreatureById(ids[k]);
            if (creature != 0 && (unsigned char)creature->IsActive() &&
                gh->IsCreatureHostile(leader, creature) != 0 &&
                IsObjectOnScreen((WorldObject*)creature, 0, marginX, marginY)) {
                result = true;
                break;
            }
        }
    }
    return result;
}
