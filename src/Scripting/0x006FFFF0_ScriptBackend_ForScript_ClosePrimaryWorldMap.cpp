#include "HideGUIScreenMessage.h"

namespace Messages {
    bool Send(void* param_1, void* param_2);
}

class CClientExoApp {
public:
    char pad0[0x114];
    void* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    static void ForScript_ClosePrimaryWorldMap();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x006FFFF0
void ScriptBackend::ForScript_ClosePrimaryWorldMap()
{
    HideGUIScreenMessage msg(L"WorldMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}
