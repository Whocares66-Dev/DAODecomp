#include <windows.h>

#define LOCSTRING_ASSIGN
#include <LocString.h>


class PlotManager {
public:
    LocString GetPlotName(ECBase::ECString* guid);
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

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPLOTNAME(int, int);
};

// FUNCTION: 0x00660390
int ScriptCommand::GETPLOTNAME(int, int)
{
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    LocString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        result = party->plotManager->GetPlotName(&name);
    if (g_pVirtualMachine->StackPushInteger(result.stringId) == 0)
        return -638;
    return 0;
}
