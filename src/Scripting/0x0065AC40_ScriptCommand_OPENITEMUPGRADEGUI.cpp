#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
    int Send(void* param_1, void* param_2);
}

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

__forceinline void* GuiSystemOf(CClientExoApp* app) { return app->guiSystem; }

class ScriptCommand {
public:
    int OPENITEMUPGRADEGUI(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065AC40
int ScriptCommand::OPENITEMUPGRADEGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ItemUpgrade"), GuiSystemOf(g_clientExoApp));
    return 0;
}
