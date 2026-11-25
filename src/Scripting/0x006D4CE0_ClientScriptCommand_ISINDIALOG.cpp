#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class GameMode {
public:
    char pad0[0x5c];
    int modeNumber;
};

class GameModeController {
public:
    char pad0[0x74];
    GameMode* currentModeObject;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D4CE0
int ClientScriptCommand::ISINDIALOG(int commandId, int argumentCount)
{
    int inDialog = 0;
    GameModeController* ctl = g_clientExoApp->gameModeController;
    if (ctl != 0) {
        GameMode* mode = ctl->currentModeObject;
        if (mode != 0 && mode->modeNumber == 4)
            inDialog = 1;
    }
    int r = g_VirtualMachine->StackPushInteger(inDialog);
    return r != 0 ? 0 : -0x27e;
}
