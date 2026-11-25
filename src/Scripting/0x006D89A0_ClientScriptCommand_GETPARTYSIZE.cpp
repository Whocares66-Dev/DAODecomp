#include "CCParty.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"

// FUNCTION: 0x006D89A0
int ClientScriptCommand::GETPARTYSIZE(int commandId, int argumentCount)
{
    int count = 0;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        int n = party->activePartyIds.InlineSize();
        count = n;
    }
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : -0x27e;
}
