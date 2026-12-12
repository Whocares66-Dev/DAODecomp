#pragma once
// sizeof 0xA8 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/SmartObject.h"
#include "Ability.h"
#include "AbilityInstance.h"

class AbilityGUIInfo : public SmartData::SmartObject
{
  public:
    virtual ~AbilityGUIInfo(); // 0x0075AC60, deleting destructor 0x0075BBF0
    AbilityGUIInfo();          // 0x0075B940

    SmartData::Attribute<Ability *, SmartData::PointerMemberLookup> abilityTemplate;         // +0x58
    SmartData::Attribute<int> row;                                                           // +0x68
    SmartData::Attribute<int> column;                                                        // +0x78
    SmartData::Attribute<int> displayState;                                                  // +0x88
    SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> abilityInstance; // +0x98
};
