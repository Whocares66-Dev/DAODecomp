#include "PartyTactics.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>




// FUNCTION: 0x006516B0
int ScriptCommand::SETTACTICPRESETID(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0)
        t->SetPresetId(id);
    return 0;
}
