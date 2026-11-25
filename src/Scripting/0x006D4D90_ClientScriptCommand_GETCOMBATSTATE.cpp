#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientCreature {
public:
    char pad0[0xc60];
    int* unkC60;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D4D90
int ClientScriptCommand::GETCOMBATSTATE(int commandId, int argumentCount)
{
    int value;
    int obj = -1;
    value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CClientCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = *c->unkC60;
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
