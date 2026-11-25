#include "CVirtualMachine.h"
#include <windows.h>

class CCCreature {
public:
    void ForScript_ClearPerceptionList();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLEARPERCEPTIONLIST(int, int);
};

// FUNCTION: 0x0065A870
int ScriptCommand::CLEARPERCEPTIONLIST(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        creature->ForScript_ClearPerceptionList();
    return 0;
}
