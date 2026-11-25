#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class Journal {
public:
    bool IsInPlotGroups(void* resref);
    unsigned char RemovePlot(void* plotResRef);
};

class CClientExoApp {
public:
    Journal* GetJournal();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEQUEST(int, int);
};

// FUNCTION: 0x00663FE0
int ScriptCommand::REMOVEQUEST(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (!j->IsInPlotGroups(&s))
            j->RemovePlot(&s);
    }
    return 0;
}
