#include "CClientExoApp.h"
#include "CCParty.h"
#include "LocString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x00661250
int ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->ForScript_SetFollowerApprovalDescription(obj, id);
    return 0;
}
