#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCreature {
public:
    int pad0[0x4b0 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4B0;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D9570
int ClientScriptCommand::GETCREATURERANK(int commandId, int argumentCount)
{
    int obj = -1;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        value = c->attr4B0.Get();
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
