#include "CameraControllerBase.h"
#include "CameraControllerExplore.h"
#include "CClientExoApp.h"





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
