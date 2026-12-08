#pragma once
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <stddef.h>

// One running or remembered cooldown of an ability (structs.csv CooldownEntry).
// timeLeft and fractionLeft are published by AbilityInstance::SetCooldownEntry
// as CooldownTime and CooldownPercentage.
class CooldownEntry
{
  public:
    CooldownEntry(int id, ECBase::ECString *tag, float duration); // 0x0071A8F0
    ~CooldownEntry();                                             // 0x0071A280
    int abilityId;                                                // +0x0
    ECBase::ECString tag;                                         // +0x4: the source item's tag, empty otherwise
    float duration;                                               // +0x20
    SmartData::Attribute<float> timeLeft;                         // +0x24
    SmartData::Attribute<float> fractionLeft;                     // +0x34
};
