#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PlotManager {
public:
    int GetFlagRewardId(ECBase::ECString* guid, int flag);
};

class CCParty {
public:
    int pad0[0x84];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTREWARDID(int, int);
};

// FUNCTION: 0x00660100
int ScriptCommand::GETPLOTREWARDID(int, int)
{
    ECBase::ECString s;
    int v;
    int value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        value = party->plotManager->GetFlagRewardId(&s, v);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
