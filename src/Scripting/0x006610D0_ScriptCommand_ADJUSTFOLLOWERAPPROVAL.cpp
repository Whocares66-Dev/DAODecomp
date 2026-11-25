#include "CClientExoApp.h"
#include "CCParty.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x006610D0
int ScriptCommand::ADJUSTFOLLOWERAPPROVAL(int, int argc)
{
    int optional = 0;
    int value;
    int amount;
    CCParty* party;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&optional) == 0)
        return -639;
    party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->ModifyFollowerApproval(value, amount);
        if (optional != 0) {
            if (g_clientExoApp->GetParty()->IsInPartyPool(value) != 0) {
                party = g_clientExoApp->GetParty();
                party->notifications.AddApprovalChange(value, amount);
            }
        }
    }
    return 0;
}
