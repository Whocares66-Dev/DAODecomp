#include "CVirtualMachine.h"
#include <windows.h>

class CCreature {
public:
    char pad0[0x7ec];
    int unk7EC;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPACKAGEAI(int, int);
};

// FUNCTION: 0x00661490
int ScriptCommand::GETPACKAGEAI(int, int)
{
    int handle;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&handle) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(handle);
    if (c != 0)
        value = c->unk7EC;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
