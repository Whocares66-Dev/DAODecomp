#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"



class PlotManager {
public:
    ECBase::ECString GetFlagName(ECBase::ECString& guid, int flagId);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTFLAGNAME(int, int);
};

// FUNCTION: 0x0065FFB0
int ScriptCommand::GETPLOTFLAGNAME(int, int)
{
    ECBase::ECString name;
    int flag;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    ECBase::ECString out;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        out = party->plotManager->GetFlagName(name, flag);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return -638;
    return 0;
}
