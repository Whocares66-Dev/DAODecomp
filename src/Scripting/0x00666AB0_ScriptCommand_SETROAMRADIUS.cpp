#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

struct CCreature {
    char pad0[0xce0];
    float roamRadius;
};



class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00666AB0
int ScriptCommand::SETROAMRADIUS(int, int)
{
    int id;
    float radius;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&radius) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->roamRadius = radius;
    return 0;
}
