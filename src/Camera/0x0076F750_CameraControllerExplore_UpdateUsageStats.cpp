class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

class CameraControllerBase {
public:
    int pad0[0x48 / 4];
    float zoomSetting;
};

class CameraControllerExplore : public CameraControllerBase {
public:
    void UpdateUsageStats(float dt);
    int pad1[(0x1B0 - 0x4C) / 4];
    float usageTimer;
    float usageZoomSum;
    unsigned int usageCloseSeconds;
    unsigned int usageTacticalSeconds;
    int pad2[(0x1C4 - 0x1BC - 4) / 4];
    unsigned int usageSeconds;
};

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
