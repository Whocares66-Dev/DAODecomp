#include "CCObject.h"
#include "EclipseGame.h"
#include "ClientAIMaster.h"
#include "CClientExoApp.h"

#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
// FUNCTION: 0x00695A90
void CCObject::UpdateFade()
{
    if (visibilityState == visibilityTarget)
        return;
    float local = GetAppliedFade();
    EclipseGame* game = EclipseGame::Get(); EC::ITimer* t = game->timerB8; unsigned int dt = t->GetDeltaMilliseconds();
    if (visibilityTarget == 1) {
        if (local >= GetFadeTargetAlpha()) {
            local = GetFadeTargetAlpha();
            visibilityState = 1;
        } else {
            local = (float)dt / 500.0 + local;
            visibilityState = 2;
        }
    } else if (visibilityTarget == 0) {
        if (local <= GetFadeTargetAlpha()) {
            local = GetFadeTargetAlpha();
            visibilityState = 0;
            if (registeredInWorld) {
                g_clientExoApp->clientAIMaster->UnregisterObject(this);
                registeredInWorld = 0;
            }
            ResetVisualState();
        } else {
            local = local - (float)dt / 500.0;
            visibilityState = 3;
        }
    }
    local = FADE_MIN(FADE_MAX(local));
    SetFade(local, fadeFlag);
}