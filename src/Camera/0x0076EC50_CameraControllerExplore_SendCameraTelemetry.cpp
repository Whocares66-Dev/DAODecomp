#include <windows.h>

namespace std {
struct wstring {
    char pad[0x1C];
    wstring();
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned tag1, unsigned tag2, void* text, int zero);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    ScriptBackend* GetOnlineFeatures();
};

class CameraControllerExplore {
public:
    char pad0[0x1B0];
    float usageTimer;
    float usageZoomSum;
    unsigned usageCloseSeconds;
    unsigned usageTacticalSeconds;
    int pad1;
    unsigned usageSeconds;
    void SendCameraTelemetry();
};

// FUNCTION: 0x0076EC50
void CameraControllerExplore::SendCameraTelemetry()
{
    if (EclipseGame::Get() != 0) {
        if (usageCloseSeconds > 0) {
            float zoom = usageZoomSum / (float)usageCloseSeconds;
            std::wstring text;
            ECBase::ECString::Format(&text, (unsigned short*)L"%0.4f", (double)zoom);
            EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414D45, 0x47434D44, &text, 0);
        }
        if (usageSeconds > 0) {
            float pct = ((float)usageTacticalSeconds / (float)usageSeconds) * 100.0;
            std::wstring text;
            ECBase::ECString::Format(&text, (unsigned short*)L"%1.1f", (double)pct);
            EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414D45, 0x47435450, &text, 0);
        }
    }
    usageCloseSeconds = 0;
    usageTimer = 0.0f;
    usageTacticalSeconds = 0;
    usageZoomSum = 0.0f;
    usageSeconds = 0;
}
