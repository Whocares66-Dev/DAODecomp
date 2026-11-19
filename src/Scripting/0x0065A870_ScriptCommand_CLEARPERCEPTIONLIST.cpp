#include <windows.h>

class CCCreature {
public:
    void ForScript_ClearPerceptionList();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void** outObject);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLEARPERCEPTIONLIST(int, int);
};

// FUNCTION: 0x0065A870
int ScriptCommand::CLEARPERCEPTIONLIST(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        creature->ForScript_ClearPerceptionList();
    return 0;
}
