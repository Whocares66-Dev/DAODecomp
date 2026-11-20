#include <string.h>

namespace std {
struct wstring {
    int pad[3];
    char buf[16];
    wstring(const char* text);
    ~wstring();
};
}

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* s, int zero);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class Endian {
public:
    static void SwapUInt32(unsigned int* v);
};

struct TelemetryInfo {
    int pad0[2];
    const char* a;      // +0x08
    int pad1[3];
    const char* b;      // +0x18
    int pad2[3];
    const char* c;      // +0x28
};

class GuiExternal {
public:
    static void SendTelemetryInfo(int p1, TelemetryInfo* info, int mode);
};

// FUNCTION: 0x0051C660
void GuiExternal::SendTelemetryInfo(int p1, TelemetryInfo* info, int mode)
{
    if (mode == 3 && EclipseGame::Get() != 0) {
        unsigned int x;
        unsigned int y;
        unsigned int bufA;
        unsigned int bufB;
        const char* pa = info->a;
        strncpy((char*)&bufA, pa, 4);
        const char* pb = info->b;
        strncpy((char*)&bufB, pb, 4);
        x = bufA;
        y = bufB;
        Endian::SwapUInt32(&x);
        Endian::SwapUInt32(&y);
        const char* pc = info->c;
        std::wstring s(pc);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(x, y, &s, 0);
    }
}
