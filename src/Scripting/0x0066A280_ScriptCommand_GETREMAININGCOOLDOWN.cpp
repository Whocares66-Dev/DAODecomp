#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreatureStats {
public:
    float ForScript_GetRemainingCooldown(unsigned int a, unsigned int b);
};



class Creature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066A280
int ScriptCommand::GETREMAININGCOOLDOWN(int, int argc)
{
    int objId = -1;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    ECBase::ECString s;
    float cooldown = 0.0f;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return -639;
    }
    cooldown = 0.0f;
    Creature* c = g_clientExoApp->GetCreatureById(objId);
    if (c) {
        CCCreatureStats* sb = c->attr.Get();
        cooldown = sb->ForScript_GetRemainingCooldown(id, (unsigned int)&s);
    }
    if (g_pVirtualMachine->StackPushFloat(cooldown) == 0)
        return -638;
    return 0;
}
