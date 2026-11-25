#include "PartyTacticEntry.h"

// FUNCTION: 0x007AD310
PartyTacticEntry::PartyTacticEntry()
    : SmartData::SmartObject(),
      enabled(false),
      target(0),
      targetId(0u),
      condition(0),
      conditionId(0u),
      command(0),
      commandParam(0),
      commandItem(0xffffffffu),
      itemName(ECBase::ECString()),
      itemIcon(ECBase::ECString())
{
    AddNamedMember(L"Enabled", &enabled);
    AddNamedMember(L"Target", &target);
    AddNamedMember(L"TargetID", &targetId);
    AddNamedMember(L"Condition", &condition);
    AddNamedMember(L"ConditionID", &conditionId);
    AddNamedMember(L"Command", &command);
    AddNamedMember(L"CommandParam", &commandParam);
    AddNamedMember(L"CommandItem", &commandItem);
    AddNamedMember(L"ItemName", &itemName);
    AddNamedMember(L"ItemIcon", &itemIcon);
    enabled.Set(true);
}
