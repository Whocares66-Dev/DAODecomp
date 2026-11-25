#include "CVirtualMachine.h"
#include <windows.h>

class CreatureObject {
public:
    char pad0[0xbd4];
    int combatantType;
};

class CClientExoApp {
public:
    CreatureObject* GetCreatureById(unsigned id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCOMBATANTTYPE(int, int);
};

// FUNCTION: 0x00664640
int ScriptCommand::GETCOMBATANTTYPE(int, int)
{
    int obj = 0xffffffff;
    int type = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CreatureObject* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        type = c->combatantType;
    return g_pVirtualMachine->StackPushInteger(type) != 0 ? 0 : -638;
}
