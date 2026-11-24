#include <windows.h>
#include "ECBase/ECString.h"



class PlotManager {
public:
    ECBase::ECString GetPlotResRef(ECBase::ECString* plotGuid);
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

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* out);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTRESREF(int, int);
};

// FUNCTION: 0x0065FD30
int ScriptCommand::GETPLOTRESREF(int, int)
{
    ECBase::ECString key;
    if (g_pVirtualMachine->StackPopString(&key) == 0)
        return -639;
    ECBase::ECString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        result = party->plotManager->GetPlotResRef(&key);
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}
