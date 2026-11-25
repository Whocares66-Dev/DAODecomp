#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreature {
public:
    void ForScript_LoadItemsFromTemplate(ECBase::ECString* name, bool flag);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int LOADITEMSFROMTEMPLATE(int, int);
};

// FUNCTION: 0x0065D8A0
int ScriptCommand::LOADITEMSFROMTEMPLATE(int, int)
{
    int flag;
    int obj;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_LoadItemsFromTemplate(&s, flag != 0);
    return 0;
}
