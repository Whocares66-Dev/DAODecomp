#include "ClusterEntry.h"

// FUNCTION: 0x00669DE0
ClusterEntry::ClusterEntry()
{
    unk4 = 0;
    unk0 = 0;
}

// FUNCTION: 0x00669E60
ClusterEntry::~ClusterEntry()
{
}

// From src/Scripting/0x00669AB0_ScriptCommand_HasAddOrRemoveAbility.cpp
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "CRules.h"

class CCCreatureStats
{
  public:
    bool HasAbility(unsigned int ability, int abilityType);
    void AddAbility(unsigned int ability, int unused, unsigned int itemId);
    void RemoveAbility(unsigned int ability, int abilityType, void *pad, int mode);
};

namespace SmartData
{
class Attribute
{
  public:
    char pad0[0xc];
    CCCreatureStats *unkC;
    __declspec(noinline) CCCreatureStats *Get();
};
} // namespace SmartData

// Stand-in body (mod-ref: does not modify memory, clobbers volatile edx) so VC8
// keeps abilityId in edi across the call in case 0xfc without reloading
// [esp+0xc].
__declspec(noinline) CCCreatureStats *SmartData::Attribute::Get()
{
    int x = (int)unkC;
    return (CCCreatureStats *)(x / 3);
}

class CCCreature
{
  public:
    char pad0[0x7c4];
    SmartData::Attribute attr;
};

class Notifications
{
  public:
    void AddUberAbilityAlert(int abilityId, unsigned int a2, unsigned int a3);
};

class CCParty
{
  public:
    int IsInPartyPool(unsigned int value);
    char pad0[0x330];
    Notifications notifications;
};

class CClientExoApp
{
  public:
    CCCreature *GetCreatureById(unsigned int id);
    CCParty *GetParty();
};
extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;

// FUNCTION: 0x00669AB0
int ScriptCommand::HasAddOrRemoveAbility(int param_1, int param_2)
{
    int objectId = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return 0xfffffd81;
    int abilityId = 0;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return 0xfffffd81;
    int notify = 0;
    if (param_2 > 2 && g_pVirtualMachine->StackPopInteger(&notify) == 0)
        return 0xfffffd81;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    int abilityType = 0;
    bool ok = g_rules->GetInt(1, abilityId, 0xe1a8f4ea, &abilityType);
    if (abilityId > 0 && creature != 0 && ok)
    {
        switch (param_1)
        {
        case 0xfc: {
            CCCreatureStats *stats = creature->attr.Get();
            bool has = stats->HasAbility(abilityId, abilityType);
            if (g_pVirtualMachine->StackPushInteger(has) == 0)
                return 0xfffffd82;
            break;
        }
        case 0xfd: {
            if (abilityType == 4)
                break;
            creature->attr.Get()->AddAbility(abilityId, abilityType, -1);
            if (notify == 0)
                break;
            if (g_clientExoApp->GetParty()->IsInPartyPool(objectId) == 0)
                break;
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddUberAbilityAlert(objectId, abilityType, abilityId);
            break;
        }
        case 0xfe:
            if (abilityType == 4)
                break;
            creature->attr.Get()->RemoveAbility(abilityId, abilityType, 0, 3);
            break;
        default:
            break;
        }
    }
    else if (param_1 == 0xfc)
    {
        if (g_pVirtualMachine->StackPushInteger(0) == 0)
            return 0xfffffd82;
    }
    return 0;
}
