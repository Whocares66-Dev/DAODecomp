#include "ClusterEntry.h"

// FUNCTION: 0x00669DE0
ClusterEntry::ClusterEntry()
{
    friendlyCount = 0;
    memberCount = 0;
}

// FUNCTION: 0x00669E60
ClusterEntry::~ClusterEntry()
{
}

// From src/Scripting/0x00669AB0_ScriptCommand_HasAddOrRemoveAbility.cpp
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CRules.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCParty.h"
#include "CClientExoApp.h"

extern CRules *g_rules;

// Out of line in the exe (the folded getter 0x0053CC40); its body is visible to
// the unit, so the ability id stays in edi across the calls.
template <>
inline __declspec(noinline) CCCreatureStats *SmartData::Attribute<CCCreatureStats *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return this->value;
}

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
            CCCreatureStats *stats = creature->stats.Get();
            bool has = stats->HasAbility(abilityId, abilityType);
            if (g_pVirtualMachine->StackPushInteger(has) == 0)
                return 0xfffffd82;
            break;
        }
        case 0xfd: {
            if (abilityType == 4)
                break;
            creature->stats.Get()->AddAbility(abilityId, abilityType, -1);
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
            creature->stats.Get()->RemoveAbility(abilityId, abilityType, 0, 3);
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
