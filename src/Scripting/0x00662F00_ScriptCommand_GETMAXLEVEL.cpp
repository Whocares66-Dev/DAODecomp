#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCParty {
public:
    char pad0[0xc4];
    int unkC4;
};

#include "CClientExoApp.h"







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
