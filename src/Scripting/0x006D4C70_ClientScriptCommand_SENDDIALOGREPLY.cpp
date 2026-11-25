#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class GameModeDialog {
public:
    unsigned char TakeReply(int reply);
    int unk00[0x5c / 4];
};

class GameMode {
public:
    int pad0[0x5c / 4];
    int modeNumber;
};

class GameModeDialogHolder {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class GameModeController {
public:
    char pad0[0x74];
    GameModeDialog* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D4C70
int ClientScriptCommand::SENDDIALOGREPLY(int commandId, int argumentCount)
{
    int reply;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&reply) == 0)
        return -0x27f;
    GameModeDialog* dlg = g_clientExoApp->gameModeController->currentModeObject;
    if (*(int*)((char*)dlg + 0x5c) == 4) {
        result = dlg->TakeReply(reply);
    }
    int r = g_VirtualMachine->StackPushInteger(result);
    return r != 0 ? 0 : -0x27e;
}
