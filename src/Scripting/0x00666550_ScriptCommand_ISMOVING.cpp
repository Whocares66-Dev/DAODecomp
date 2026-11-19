#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class CCreature {
public:
    char pad0[0xb20];
    int unk0B20;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISMOVING(int, int);
};

// FUNCTION: 0x00666550
int ScriptCommand::ISMOVING(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int moving = 0;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        moving = c->unk0B20 != 0;
    return g_pVirtualMachine->StackPushInteger(moving) ? 0 : -638;
}
