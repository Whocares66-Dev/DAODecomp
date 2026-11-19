#include <windows.h>

class CCCreature {
public:
    void ForScript_SpawnBodyBag(bool spawn);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SPAWNBODYBAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065E3A0
int ScriptCommand::SPAWNBODYBAG(int, int argc)
{
    int obj = -1;
    int v = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SpawnBodyBag(v != 0);
    return 0;
}
