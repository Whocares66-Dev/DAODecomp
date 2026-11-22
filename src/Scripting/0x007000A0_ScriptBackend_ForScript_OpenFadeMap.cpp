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
    void ForScript_OpenFadeMap();
};

// FUNCTION: 0x007000A0
void ScriptBackend::ForScript_OpenFadeMap()
{
    SetFullScreenGUIMessage msg(L"FadeMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}

