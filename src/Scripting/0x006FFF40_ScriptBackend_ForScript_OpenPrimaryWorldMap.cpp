#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
class CClientExoApp {
public:
    char pad0[0x114];
    void* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
    bool Send(void* param_1, void* param_2);
}

class ScriptBackend {
public:
    int pad0[1];
    void ForScript_OpenPrimaryWorldMap();
};

// FUNCTION: 0x006FFF40
void ScriptBackend::ForScript_OpenPrimaryWorldMap()
{
    SetFullScreenGUIMessage msg(L"WorldMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}
