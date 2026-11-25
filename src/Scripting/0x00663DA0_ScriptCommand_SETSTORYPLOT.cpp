#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PlotManager {
public:
    ECBase::ECString GetPlotResRef(const ECBase::ECString& plotGuid);
};

class Journal {
public:
    void SetStoryPlot(ECBase::ECString w0);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    Journal* GetJournal();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETSTORYPLOT(int, int);
};

// FUNCTION: 0x00663DA0
int ScriptCommand::SETSTORYPLOT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        PlotManager* pm = party->plotManager;
        Journal* j = g_clientExoApp->GetJournal();
        if (j != 0 && pm != 0) {
            j->SetStoryPlot(pm->GetPlotResRef(s));
        }
    }
    return 0;
}
