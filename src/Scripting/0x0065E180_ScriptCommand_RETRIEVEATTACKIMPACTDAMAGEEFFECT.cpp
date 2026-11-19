#include <windows.h>

class ScriptBackend;

class ScriptEffect {
public:
    virtual void Release(int flags);
};

class CCreature {
public:
    char pad0[0xc60];
    ScriptBackend* backend;
};

class ScriptBackend {
public:
    ScriptEffect* ForScript_GetAttackImpactDamageEffect(int id);
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int);
};

// FUNCTION: 0x0065E180
int ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int)
{
    unsigned int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    ScriptEffect* b = 0;
    CCreature* c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0) {
        ScriptBackend* be = c->backend;
        b = be->ForScript_GetAttackImpactDamageEffect(id);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, (int)b) == 0)
        return -638;
    if (b != 0)
        b->Release(1);
    return 0;
}
