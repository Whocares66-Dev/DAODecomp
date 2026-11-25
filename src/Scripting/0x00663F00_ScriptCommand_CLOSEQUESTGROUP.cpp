#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class Journal {
public:
    bool IsInPlotGroups(void* resref);
    void CompletePlot(void* resref, bool fireEvent);
    void CompletePlotGroup(void* groupName, unsigned char postEvent);
};

class CClientExoApp {
public:
    Journal* GetJournal();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLOSEQUESTGROUP(int, int);
};

// FUNCTION: 0x00663F00
int ScriptCommand::CLOSEQUESTGROUP(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (j->IsInPlotGroups(&s))
            j->CompletePlotGroup(&s, 0);
        else
            j->CompletePlot(&s, false);
    }
    return 0;
}
