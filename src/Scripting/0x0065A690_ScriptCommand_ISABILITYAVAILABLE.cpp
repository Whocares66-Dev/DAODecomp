#include <windows.h>

class CCCreatureStats;

class CCCreature {
public:
    CCCreatureStats* GetStats();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

class CCCreatureStats {
public:
    bool IsAbilityAvailable(int ability);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISABILITYAVAILABLE(int, int);
};

// FUNCTION: 0x0065A690
int ScriptCommand::ISABILITYAVAILABLE(int, int)
{
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    int ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    CCCreatureStats* stats = 0;
    if (creature != 0)
        stats = creature->GetStats();
    if (stats != 0) {
        bool available = stats->IsAbilityAvailable(ability);
        g_pVirtualMachine->StackPushInteger(available);
    } else {
        if (g_pVirtualMachine->StackPushInteger(0) == 0)
            return -638;
    }
    return 0;
}
