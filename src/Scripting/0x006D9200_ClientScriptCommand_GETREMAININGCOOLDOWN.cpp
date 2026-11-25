#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreatureStats {
public:
    float ForScript_GetRemainingCooldown(unsigned int a, unsigned int b);
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute stats;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETREMAININGCOOLDOWN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9200
int ClientScriptCommand::GETREMAININGCOOLDOWN(int commandId, int argumentCount)
{
    int objectId = 0xffffffff;
    int cooldownId;
    float remaining;

    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    cooldownId = 0;
    if (g_VirtualMachine->StackPopInteger(&cooldownId) == 0)
        return -0x27f;
    ECBase::ECString name;
    if (argumentCount >= 3) {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return -0x27f;
    }
    remaining = 0.0f;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        CCCreatureStats* sb = creature->stats.Get();
        remaining = sb->ForScript_GetRemainingCooldown(cooldownId, (unsigned int)&name);
    }
    if (g_VirtualMachine->StackPushFloat(remaining) == 0)
        return -0x27e;
    return 0;
}
