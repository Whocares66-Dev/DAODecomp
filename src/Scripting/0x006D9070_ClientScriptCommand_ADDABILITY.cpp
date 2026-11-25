#include "SmartData/Attribute.h"
#include <windows.h>

class CCCreatureStats;


class CCCreatureStats {
public:
    void AddAbility(unsigned int ability, int type, int value);
    bool HasAbility(unsigned int ability, int abilityType);
};

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;
};

class Notifications {
public:
    void AddUberAbilityAlert(unsigned int obj, int out, int count);
};

class CCParty {
public:
    int IsInPartyPool(unsigned int value);
    char pad0[0x330];
    Notifications notifications;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

#include "CRules.h"

class CVirtualMachineStack
{
public:
    int pad0[3];
    int* types;
    int* values;
    int GetDword_0x0();
    void Truncate(int index);
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopInteger(int* out);
    int StackPopObject(unsigned int* out);
    int StackPushInteger(int value);
};

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return pad0[0]; }

int CVirtualMachine::StackPopInteger(int* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    --n;
    if (stack.types[n] != 3) {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}




extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

class ClientScriptCommand {
public:
    int ADDABILITY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9070
int ClientScriptCommand::ADDABILITY(int commandId, int argumentCount)
{
    unsigned int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int count = 0;
    if (g_VirtualMachine->StackPopInteger(&count) == 0)
        return -0x27f;
    int arg = 0;
    if (argumentCount > 2 && g_VirtualMachine->StackPopInteger(&arg) == 0)
        return -0x27f;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    int out = 0;
    bool ok = g_rules->GetInt(1, (volatile int&)count, 0xe1a8f4ea, &out);
    int ability = count;
    if ((int)ability > 0 && creature && ok) {
        switch (commandId) {
        case 0x7c:
            if (out != 4) {
                creature->stats.Get()->AddAbility(ability, out, -1);
                if (arg && g_clientExoApp->GetParty()->IsInPartyPool(obj)) {
                    CCParty* party = g_clientExoApp->GetParty();
                    party->notifications.AddUberAbilityAlert(obj, out, (volatile int&)count);
                }
            }
            break;
        case 0x7d: {
            CCCreatureStats* stats = creature->stats.Get();
            int result = stats->HasAbility(ability, out);
            if (!g_VirtualMachine->StackPushInteger(result))
                return -0x27e;
            break;
        }
        }
    } else if (commandId == 0x7d) {
        if (!g_VirtualMachine->StackPushInteger(0))
            return -0x27e;
    }
    return 0;
}
