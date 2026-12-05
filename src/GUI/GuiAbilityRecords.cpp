#include "PCH/GUIPCH.h"
#include "GuiAbilityRecords.h"
#include "Ability.h"
#include "CRules.h"
#include "DeletingMap.h"

extern CRules *g_rules;
extern DeletingMap<unsigned int, Ability *> g_guiAbilityRecords;

// The pointer-valued lookup is the folded body at 0x0051F4F0.
template <> inline __declspec(noinline) Ability *&Map<unsigned int, Ability *>::FindValue(const unsigned int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
}

// FUNCTION: 0x0062C730
Ability *GuiAbilityRecords::Find(unsigned int row)
{
    Ability *result = 0;
    if (g_guiAbilityRecords.entries.find(row) != g_guiAbilityRecords.entries.end())
        return g_guiAbilityRecords.FindValue(row);
    unsigned int id;

    struct
    {
        int guiType, useType;
        float upkeepCost;
        int showInCharGen;
        unsigned char guiFlag;

        int prerequisiteLevel, nameStrRef, prerequisiteValue, descriptionStrRef, column07342EA2, tooltipStrRef;
        float cost;
        int conditions;
        float cooldown;
        int prerequisiteAttribute, abilityType;
    } fields;
    struct
    {
        int prerequisiteAbility, targetType;
    } extra;
    fields.cooldown = 0.0;
    fields.cost = 0.0;
    fields.abilityType = -1;
    fields.upkeepCost = 0.0;
    fields.useType = -1;
    extra.targetType = -1;
    extra.prerequisiteAbility = -1;
    fields.prerequisiteLevel = -1;
    fields.prerequisiteAttribute = -1;
    fields.prerequisiteValue = -1;
    fields.guiType = -1;
    fields.nameStrRef = -1;
    fields.descriptionStrRef = -1;
    fields.tooltipStrRef = -1;
    fields.showInCharGen = -1;
    fields.guiFlag = 0;
    fields.conditions = -1;
    fields.column07342EA2 = -1;

    ECBase::ECString label;
    {
        ECBase::ECString icon;
        id = row;
        if (!g_rules->GetInt(1, id, 0xe1a8f4ea, &fields.abilityType))
            goto finished;
        if (g_rules->GetInt(1, id, 0xacefc4c2, &fields.useType) &&
            g_rules->GetInt(1, id, 0x0f642429, &extra.targetType) &&
            g_rules->GetInt(1, id, 0xece22f72, &fields.showInCharGen) &&
            g_rules->GetString(1, id, 0xb49ca166, &label) && g_rules->GetString(1, id, 0xbcddb871, &icon) &&
            g_rules->GetInt(1, id, 0x04d6c80a, &extra.prerequisiteAbility) &&
            g_rules->GetInt(1, id, 0xe17ef364, &fields.prerequisiteLevel) &&
            g_rules->GetInt(1, id, 0xb15c2b51, &fields.prerequisiteAttribute) &&
            g_rules->GetInt(1, id, 0x7cfe85d1, &fields.prerequisiteValue) &&
            g_rules->GetInt(1, id, 0xde32796d, &fields.guiType) &&
            g_rules->GetInt(1, id, 0xb1caee1d, &fields.conditions) &&
            g_rules->GetInt(1, id, 0x07342ea2, &fields.column07342EA2) &&
            g_rules->GetFloat(1, id, 0x17f393ba, &fields.cooldown) &&
            g_rules->GetFloat(1, id, 0xf03d763e, &fields.cost) &&
            g_rules->GetFloat(1, id, 0x277e5e68, &fields.upkeepCost) &&
            g_rules->GetBool(0x6f, fields.guiType, 0x9c01305e, &fields.guiFlag) &&
            g_rules->GetInt(1, id, 0x3273f70d, &fields.nameStrRef) &&
            g_rules->GetInt(1, id, 0x50a903b6, &fields.descriptionStrRef) &&
            g_rules->GetInt(1, id, 0xca603b31, &fields.tooltipStrRef))
        {
            result = new Ability;
            Ability *ability = result;
            ability->abilityId.Set(id);
            ability->m068.Set(fields.abilityType);
            ability->m168.Set(extra.prerequisiteAbility);
            ability->m178.Set(fields.prerequisiteLevel);
            ability->m188.Set(fields.prerequisiteAttribute);
            ability->m198.Set(fields.prerequisiteValue);
            ability->type.Set(fields.guiType);
            ability->m0F8.Set(fields.conditions);
            ability->m108.Set(fields.column07342EA2);
            ability->m118.Set(fields.cooldown);
            ability->m128.Set(fields.cost);
            ability->m138.Set(fields.upkeepCost);
            ability->m088.Set(fields.showInCharGen);
            bool guiFlag;
            memcpy(&guiFlag, &fields.guiFlag, sizeof(guiFlag));
            ability->m098.Set(guiFlag);
            ability->m078.Set(fields.useType);
            switch ((unsigned)fields.useType - 1)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            default:
                ability->m078.Set(1);
            }
            ability->m0A8.Set(label);
            ability->m1C8.Set(fields.nameStrRef);
            ability->m1D8.Set(fields.descriptionStrRef);
            ability->m1E8.Set(fields.tooltipStrRef);
            ability->m0D0.Set(icon);
            g_guiAbilityRecords.entries.insert(std::make_pair(id, ability));
        }
    }
finished:
    return result;
}

// FUNCTION: 0x0062CD20
unsigned int GuiAbilityRecords::FindPrereqRoot(unsigned int abilityId, int maxSteps)
{
    Ability *ability = Find(abilityId);
    if (ability == 0)
        return abilityId;

    int steps = maxSteps;
    while (ability != 0)
    {
        if (steps == 0)
            break;
        if (ability->m168.Get() == 0)
            break;
        --steps;
        abilityId = ability->m168.Get();
        ability = Find(abilityId);
    }
    return abilityId;
}
