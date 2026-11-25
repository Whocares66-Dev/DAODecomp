#include "HideGUIScreenMessage.h"

namespace Messages {
    bool Send(void* param_1, void* param_2);
}

#include "CClientExoApp.h"



class ScriptBackend {
public:
    static void ForScript_ClosePrimaryWorldMap();
};

// FUNCTION: 0x006FFFF0
void ScriptBackend::ForScript_ClosePrimaryWorldMap()
{
    HideGUIScreenMessage msg(L"WorldMap");
    void* mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, mode);
}
