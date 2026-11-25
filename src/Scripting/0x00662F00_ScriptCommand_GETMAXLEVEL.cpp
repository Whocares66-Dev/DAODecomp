#include "CVirtualMachine.h"
#include <windows.h>

class CCParty {
public:
    char pad0[0xc4];
    int unkC4;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};



extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETMAXLEVEL(int, int);
};

// FUNCTION: 0x00662F00
int ScriptCommand::GETMAXLEVEL(int, int)
{
    int level = 0;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        level = party->unkC4;
    int r = g_pVirtualMachine->StackPushInteger(level);
    return (r != 0) ? 0 : -639;
}
