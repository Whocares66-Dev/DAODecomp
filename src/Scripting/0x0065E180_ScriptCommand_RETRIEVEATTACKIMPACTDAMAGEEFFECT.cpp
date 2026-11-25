#include "CVirtualMachine.h"
#include <windows.h>

class ScriptEffect {
public:
    virtual void Release(int flags);
};

class CCCombatData {
public:
    void* ForScript_GetAttackImpactDamageEffect(void* id);
};

class CCCreature {
public:
    char pad0[0xc60];
    CCCombatData* combatData;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int);
};

// FUNCTION: 0x0065E180
int ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int)
{
    int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    ScriptEffect* b = 0;
    CCCreature* c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0) {
        CCCombatData* cd = c->combatData;
        b = (ScriptEffect*)cd->ForScript_GetAttackImpactDamageEffect((void*)id);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, (void *)(int)b) == 0)
        return -638;
    if (b != 0)
        b->Release(1);
    return 0;
}
