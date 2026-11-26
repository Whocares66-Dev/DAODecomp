#include "GuiExternal.h"
#include <string.h>
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "GUI/ScaleformManager.h"
#include "gfx/GFxPlayer.h"

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, ECBase::ECString* s, int zero);
};

namespace Endian {
void SwapUInt32(unsigned int* v);
}

struct TelemetryInfo {
    int pad0[2];
    const char* a;      // +0x08
    int pad1[3];
    const char* b;      // +0x18
    int pad2[3];
    const char* c;      // +0x28
};

extern GUI::ScaleformManager* g_scaleformManager;


// From src/GUI/0x0051C660_GuiExternal_SendTelemetryInfo.cpp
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
        ECBase::ECString s(pc);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(x, y, &s, 0);
    }
}

// From src/GUI/0x0051C760_GuiExternal_FilterKeyboardInput.cpp
// FUNCTION: 0x0051C760
void GuiExternal::FilterKeyboardInput(int unused, const GFxValue* args, int argc)
{
    if (argc == 1) {
        if (EclipseGame::Get() != 0) {
            ECBase::ECString filter(args->GetString());
            g_scaleformManager->SetKeyboardFilter(filter);
        }
    }
}
