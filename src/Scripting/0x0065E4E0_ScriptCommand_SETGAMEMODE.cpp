#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GameModeController {
public:
    void SetGameMode(int mode, int a, int* b);
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETGAMEMODE(int, int);
};

// FUNCTION: 0x0065E4E0
int ScriptCommand::SETGAMEMODE(int, int)
{
    int mode;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    g_clientExoApp->gameModeController->SetGameMode(mode, 0, 0);
    return 0;
}
