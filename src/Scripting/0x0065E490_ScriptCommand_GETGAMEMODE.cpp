#include <windows.h>

class GameModeController {
public:
    int GetGameMode();
    int pad0[0x88 / 4];
    int previousMode;
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETGAMEMODE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065E490
int ScriptCommand::GETGAMEMODE(int, int)
{
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 6)
        mode = g_clientExoApp->gameModeController->previousMode;
    int r = g_pVirtualMachine->StackPushInteger(mode);
    return (r != 0) ? 0 : -638;
}
