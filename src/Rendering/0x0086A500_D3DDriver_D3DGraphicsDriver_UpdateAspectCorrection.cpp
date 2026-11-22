#include <windows.h>
#include <math.h>

class Stub {
public:
    char GetByte_0xC();
};

class CClientOptions {
public:
    int pad0[0x520 / 4];
};

extern CClientOptions* g_ClientOptions;

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x12c / 4];
    void* parameterCopy;  // +0x12C
    int pad1[(0x7368 - 0x130) / 4];
    float aspectCorrection;  // +0x7368
    void UpdateAspectCorrection();
};
}

static __forceinline float U2F(unsigned int v) { return (float)v; }

// FUNCTION: 0x0086A500
void D3DDriver::D3DGraphicsDriver::UpdateAspectCorrection()
{
    float local_e4 = 1.0f;
    bool bVar6;
    if (g_ClientOptions == 0 ||
        ((Stub*)&g_ClientOptions->pad0[0x520 / 4])->GetByte_0xC() == 0) {
        bVar6 = false;
    } else {
        bVar6 = true;
    }
    void* pvVar1 = parameterCopy;
    if (pvVar1 != 0 && *(int*)((char*)pvVar1 + 0x30) == 0 && !bVar6) {
        DEVMODEW local_e0;
        local_e0.dmSize = 0xdc;
        local_e0.dmDriverExtra = 0;
        BOOL BVar8 = EnumDisplaySettingsW(NULL, (DWORD)-2, &local_e0);
        if (BVar8 != 0 && (local_e0.dmFields & 0x80000) != 0 &&
            (local_e0.dmFields & 0x100000) != 0) {
            unsigned w = *(unsigned*)((char*)parameterCopy + 0x10);
            unsigned h = *(unsigned*)((char*)parameterCopy + 0x14);
            if ((local_e0.dmFields & 0x80) != 0) {
                if (local_e0.dmOrientation == 0 || local_e0.dmOrientation == 2)
                    local_e4 = ((float)local_e0.dmPelsWidth / (float)w) / ((float)local_e0.dmPelsHeight / (float)h);
                else
                    local_e4 = ((float)local_e0.dmPelsHeight / (float)h) / ((float)local_e0.dmPelsWidth / (float)w);
            } else {
                local_e4 = ((float)local_e0.dmPelsWidth / (float)w) / ((float)local_e0.dmPelsHeight / (float)h);
            }
        }
    }
    float d = 1.0f - local_e4;
    d = (float)fabs(d);
    if (d > 0.05f) aspectCorrection = local_e4; else aspectCorrection = 1.0f;
}




