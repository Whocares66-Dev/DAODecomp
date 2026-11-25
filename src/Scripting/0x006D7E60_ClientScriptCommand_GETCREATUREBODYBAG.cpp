#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

struct CCreature {
    char pad0[0x790];
    unsigned int field790;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7E60
int ClientScriptCommand::GETCREATUREBODYBAG(int commandId, int argumentCount)
{
    void* obj;
    unsigned int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    CCreature* c = g_clientExoApp->GetCreatureById((int)obj);
    if (c != 0)
        id = c->field790;
    int r = g_VirtualMachine->StackPushObject((int)id);
    return r != 0 ? 0 : -0x27e;
}
