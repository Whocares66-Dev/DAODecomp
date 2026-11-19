#include <windows.h>

namespace std {
template<class K>
class set {
public:
    bool Contains(const K* key);
};
}

class CCCreature {
public:
    char pad0[0xc18];
    std::set<unsigned int> perceivedIds;
    bool IsInsideTriggerOrAOE(unsigned int id);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int IsPerceivingOrInAOE(int, int);
};

// FUNCTION: 0x0066E040
int ScriptCommand::IsPerceivingOrInAOE(int param_1, int)
{
    unsigned int creatureId;
    unsigned int targetId;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(creatureId);
    if (c != 0) {
        bool r;
        if (param_1 == 0xaa) {
            unsigned int k = targetId;
            r = c->perceivedIds.Contains(&k);
        } else {
            r = c->IsInsideTriggerOrAOE(targetId);
        }
        value = (unsigned int)r;
    }
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : -638;
}
