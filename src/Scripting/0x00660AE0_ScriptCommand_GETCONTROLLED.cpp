#include "CVirtualMachine.h"
#include <windows.h>

class CCParty {
public:
    char pad0[0x0];
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    int GetControlledCreatureId();
};



extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCONTROLLED(int, int);
};

// FUNCTION: 0x00660AE0
int ScriptCommand::GETCONTROLLED(int, int)
{
    int id = -1;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        id = g_clientExoApp->GetControlledCreatureId();
    if (g_pVirtualMachine->StackPushObject(id) != 0)
        return 0;
    return -638;
}
