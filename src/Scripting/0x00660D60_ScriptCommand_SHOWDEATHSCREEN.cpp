#include <windows.h>

class CCParty;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GameModeController {
public:
    void SetGameMode(int mode, int a, int b);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    void ForScript_ShowDeathScreen(bool show);
};

class ScriptCommand {
public:
    int SHOWDEATHSCREEN(int, int);
};

// FUNCTION: 0x00660D60
int ScriptCommand::SHOWDEATHSCREEN(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    reinterpret_cast<ScriptBackend*>(g_clientExoApp->GetParty())->ForScript_ShowDeathScreen(a == 1);
    g_clientExoApp->gameModeController->SetGameMode(2, 0, 0);
    return 0;
}
