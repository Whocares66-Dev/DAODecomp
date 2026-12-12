// The original translation unit of the object 0x0075AA50..0x0075BC10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Ability.h"
#include "AbilityGUIInfo.h"

// FUNCTION: 0x0075AA50
Ability::~Ability()
{
}

// FUNCTION: 0x0075AC60
AbilityGUIInfo::~AbilityGUIInfo()
{
}

// FUNCTION: 0x0075AD40
Ability::Ability()
    : abilityId(0u), abilityType(0u), m078(0u), showInCharGen(0u), requiresCombatTraining(false),
      name(ECBase::ECString()), m0D0(ECBase::ECString()), conditions(0u), conditionMode(0u), cooldown(0.0f), cost(0.0f),
      costUpkeep(0.0f), costPerHit(0.0f), prereqAbility(0), m168(-1), prereqLevel(0), prereqAttributeId(-1),
      prereqAttributeValue(-1), speed(0), type(-1), nameStrRef(-1), descStrRef(-1), tooltipStrRef(-1), rank(0)
{
    AddNamedMember(L"ID", &abilityId);
    AddNamedMember(L"AbilityType", &abilityType);
    AddNamedMember(L"UseType", &m078);
    AddNamedMember(L"ShowInChargen", &showInCharGen);
    AddNamedMember(L"RequiresCombatTraining", &requiresCombatTraining);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Icon", &m0D0);
    AddNamedMember(L"Conditions", &conditions);
    AddNamedMember(L"ConditionMode", &conditionMode);
    AddNamedMember(L"Cooldown", &cooldown);
    AddNamedMember(L"Cost", &cost);
    AddNamedMember(L"CostUpkeep", &costUpkeep);
    AddNamedMember(L"CostPerHit", &costPerHit);
    AddNamedMember(L"PrereqAbility", &prereqAbility);
    AddNamedMember(L"PrereqAbilityID", &m168);
    AddNamedMember(L"PrereqLevel", &prereqLevel);
    AddNamedMember(L"PrereqAttributeID", &prereqAttributeId);
    AddNamedMember(L"PrereqAttributeValue", &prereqAttributeValue);
    AddNamedMember(L"Speed", &speed);
    AddNamedMember(L"GUIType", &type);
    AddNamedMember(L"NameStrRef", &nameStrRef);
    AddNamedMember(L"DescStrRef", &descStrRef);
    AddNamedMember(L"TooltipStrRef", &tooltipStrRef);
    AddNamedMember(L"Rank", &rank);
}

// FUNCTION: 0x0075B940
AbilityGUIInfo::AbilityGUIInfo() : abilityTemplate(0), row(0), column(0), displayState(0), abilityInstance(0)
{
    AddNamedMember(L"AbilityTemplate", &abilityTemplate);
    AddNamedMember(L"Row", &row);
    AddNamedMember(L"Column", &column);
    AddNamedMember(L"DisplayState", &displayState);
    AddNamedMember(L"AbilityInstance", &abilityInstance);
}
