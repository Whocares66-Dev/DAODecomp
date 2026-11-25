#include "CVirtualMachine.h"
#include <windows.h>

class Creature {
public:
    int pad0[0x2f4];
    int unkBD0;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCREATURETREASURECATEGORY(int, int);
};

// FUNCTION: 0x0065F430
int ScriptCommand::GETCREATURETREASURECATEGORY(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    Creature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = c->unkBD0;
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
