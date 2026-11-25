#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PlotManager {
public:
    bool GetPlotFlag(ECBase::ECString* guid, unsigned int flag, bool runScript, int owner);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CCCreature {
public:
    CCParty* GetParty();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int unk0;
    int unk4;
    int mode;
    int GetPartyPlotFlag(int, int);
};

// FUNCTION: 0x00660200
int ScriptCommand::GetPartyPlotFlag(int param_1, int param_2)
{
    unsigned int value = 0;
    int a = 0;
    int b = 0;
    int obj;
    ECBase::ECString name;
    CCParty* party;
    CCCreature* creature;

    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (param_1 == 0x294) {
        if (g_pVirtualMachine->StackPopInteger(&a) == 0)
            return -639;
        if (param_2 > 3) {
            if (g_pVirtualMachine->StackPopInteger(&b) == 0)
                return -639;
        }
    }
    party = g_clientExoApp->GetParty();
    if (party == 0) {
        creature = (CCCreature*)g_clientExoApp->GetCreatureById(obj);
        if (creature != 0) {
            party = creature->GetParty();
            if (party != 0)
                goto have;
        }
    } else {
have:
        if (party->plotManager != 0 && param_1 == 0x294) {
            value = party->plotManager->GetPlotFlag(&name, a, b != 0, this->mode);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
