#include <windows.h>

class CCParty;
class Orders {
public:
    void Attack(int targetId, void* target);
};

class GameModeController {
public:
    int pad0[0x2b];
    Orders* orders;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
    char pad0[0x114];
    GameModeController* gameModeController;
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int PERFORMATTACK(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4420
int ClientScriptCommand::PERFORMATTACK(int commandId, int argumentCount)
{
    void* target;
    if (g_VirtualMachine->StackPopObject(&target) == 0)
        return -0x27f;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        gmc->orders->Attack(id, target);
    }
    return 0;
}
