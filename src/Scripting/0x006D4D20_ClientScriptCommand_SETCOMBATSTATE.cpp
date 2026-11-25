#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreature {
public:
    void SetCombatState(int state);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D4D20
int ClientScriptCommand::SETCOMBATSTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return -0x27f;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state == 1);
    return 0;
}
