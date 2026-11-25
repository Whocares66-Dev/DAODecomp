#include "ScriptCommand.h"
#include <windows.h>
#include "ShowPartyPickerMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {

void Send(void* a, void* b);
}



class GameModeController {
public:
    char pad0[0x58];
    void** modes;
};

#include "CClientExoApp.h"





// FUNCTION: 0x006635E0
int ScriptCommand::SHOWPARTYPICKERGUI(int, int)
{
    ShowPartyPickerMessage msg;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    void* v = *gmc->modes;
    Messages::Send(&msg, v);
    return 0;
}
