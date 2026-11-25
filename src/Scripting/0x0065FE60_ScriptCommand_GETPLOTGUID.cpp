#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>

class PlotManager {
public:
    bool GetPlotGuidByResRef(ECBase::ECString* resRef, ECBase::ECString* guidOut);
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
    int GETPLOTGUID(int, int);
};

// FUNCTION: 0x0065FE60
int ScriptCommand::GETPLOTGUID(int, int)
{
    ECBase::ECString resRef;
    if (g_pVirtualMachine->StackPopString(&resRef) == 0)
        return -639;
    ECBase::ECString guid;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        if (!party->plotManager->GetPlotGuidByResRef(&resRef, &guid)) {
            guid = "";
        }
    }
    if (g_pVirtualMachine->StackPushString(&guid) == 0)
        return -638;
    return 0;
}
