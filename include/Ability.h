#pragma once
// sizeof 0x208
#include "SmartData/Attribute.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"

class Ability : public SmartData::SmartObject
{
  public:
    virtual ~Ability(); // 0x0075AA50, deleting destructor 0x0075B920
    Ability();          // 0x0075AD40

    SmartData::Attribute<unsigned int> abilityId;                                  // +0x58
    SmartData::Attribute<unsigned int> abilityType;                                // +0x68
    SmartData::Attribute<unsigned int> useType;                                    // +0x78 UseType
    SmartData::Attribute<unsigned int> showInCharGen;                              // +0x88
    SmartData::Attribute<bool> requiresCombatTraining;                             // +0x98
    SmartData::Attribute<ECBase::ECString> name;                                   // +0xA8
    SmartData::Attribute<ECBase::ECString> icon;                                   // +0xD0 Icon
    SmartData::Attribute<unsigned int> conditions;                                 // +0xF8
    SmartData::Attribute<unsigned int> conditionMode;                              // +0x108
    SmartData::Attribute<float> cooldown;                                          // +0x118
    SmartData::Attribute<float> cost;                                              // +0x128
    SmartData::Attribute<float> costUpkeep;                                        // +0x138
    SmartData::Attribute<float> costPerHit;                                        // +0x148
    SmartData::Attribute<Ability *, SmartData::PointerMemberLookup> prereqAbility; // +0x158
    SmartData::Attribute<int> prereqAbilityId;                                     // +0x168 PrereqAbilityID
    SmartData::Attribute<int> prereqLevel;                                         // +0x178
    SmartData::Attribute<int> prereqAttributeId;                                   // +0x188
    SmartData::Attribute<int> prereqAttributeValue;                                // +0x198
    SmartData::Attribute<int> speed;                                               // +0x1A8
    SmartData::Attribute<int> guiType;                                             // +0x1B8 GUIType
    SmartData::Attribute<int> nameStrRef;                                          // +0x1C8
    SmartData::Attribute<int> descStrRef;                                          // +0x1D8
    SmartData::Attribute<int> tooltipStrRef;                                       // +0x1E8
    SmartData::Attribute<int> rank;                                                // +0x1F8
};
