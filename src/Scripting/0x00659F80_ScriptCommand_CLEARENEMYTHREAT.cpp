#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_ClearEnemyThreat(unsigned int objectId);
};

struct CCreature {
    char pad0[0xc60];
    char* backendBase;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLEARENEMYTHREAT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659F80
int ScriptCommand::CLEARENEMYTHREAT(int, int)
{
    unsigned int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return 0xfffffd81;
    unsigned int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return 0xfffffd81;
    CCreature* c = g_clientExoApp->GetCreatureById(a);
    if (c != 0)
        ((ScriptBackend*)(c->backendBase + 0xc))->ForScript_ClearEnemyThreat(b);
    return 0;
}
