#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "PlotManager.h"
#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065FB90
int ScriptCommand::SetPartyPlotFlag(int argc, int argc2)
{
    int flag = 0;
    int value = 0;
    int callScript = 0;
    ECBase::ECString name;
    int guid;
    if (g_pVirtualMachine->StackPopObject(&guid) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (argc == 0x295) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (argc == 0x295 && argc2 >= 5) {
        if (g_pVirtualMachine->StackPopInteger(&callScript) == 0)
            return -639;
    }
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(guid);
        if (creature != 0)
            party = creature->GetParty();
    }
    if (party != 0 && party->plotManager != 0 && argc == 0x295)
        party->plotManager->SetPlotFlag(&name, flag, value != 0, callScript != 0, selfId);
    return 0;
}
