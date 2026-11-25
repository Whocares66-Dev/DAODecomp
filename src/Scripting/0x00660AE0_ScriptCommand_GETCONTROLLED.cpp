#include "ScriptCommand.h"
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

#include "CClientExoApp.h"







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
