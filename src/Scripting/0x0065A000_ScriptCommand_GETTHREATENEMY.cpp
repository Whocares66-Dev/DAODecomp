#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushObject(int value);
};

class ScriptBackend {
public:
    unsigned int ForScript_GetThreatEnemy(unsigned int index);
};

class ScriptBackendOwner {
public:
    char pad0[0xc];
};

class CCreature {
public:
    char pad0[0xc60];
    ScriptBackendOwner* owner;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETTHREATENEMY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065A000
int ScriptCommand::GETTHREATENEMY(int, int)
{
    int obj = -1;
    unsigned int value = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int idx = 0;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        ScriptBackendOwner* o = c->owner;
        value = ((ScriptBackend*)((char*)o + 0xc))->ForScript_GetThreatEnemy(idx);
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return -638;
}
