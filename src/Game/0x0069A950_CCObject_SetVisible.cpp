// Candidate for 0x0069A950 CCObject::SetVisible.

#include "CCArea.h"
#include "ClientAIMaster.h"
#include "CClientExoApp.h"
#include "CCObject.h"

// No header declares the input singleton (Input::Get 0x00891C30, Input::IsDown 0x00892340).
class Input {
public:
    static Input* Get();
    bool IsDown(const int& key);
};

// FUNCTION: 0x0069A950
void CCObject::SetVisible(bool show)
{
    if (visible == (unsigned char)show) {
        return;
    }
    int mode = g_clientExoApp->GetGameMode();
    bool immediate;
    if (mode == 0 || mode == 1) {
        immediate = true;
    } else {
        immediate = false;
    }
    visible = (unsigned char)show;
    if (show) {
        if (registeredInWorld == 0) {
            g_clientExoApp->clientAIMaster->AddObject(this);
            registeredInWorld = 1;
        }
        CCArea* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            AddToScene(area->scene);
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(CGameObject_data.Get())) {
                ApplyAllEffects(0);
            }
            if (immediate) {
                SetVisibilityTarget(1);
            } else {
                SetVisibilityImmediate(1);
            }
        }
    } else {
        if (immediate) {
            SetVisibilityTarget(0);
        } else {
            SetVisibilityImmediate(0);
            if (registeredInWorld != 0) {
                g_clientExoApp->clientAIMaster->UnregisterObject(this);
                registeredInWorld = 0;
            }
            ResetVisualState();
        }
    }
    UpdateFade();
    UpdatePlotMarker();
    bool first = Input::Get()->IsDown(0x2d);
    bool second = Input::Get()->IsDown(0x2d);
    UpdateInteractionMarker(first, second);
    ApplyShownInRoomFlag();
}
