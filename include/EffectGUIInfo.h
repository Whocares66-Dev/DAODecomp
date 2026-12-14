#pragma once
// EffectGUIInfo: promoted from the generated draft; offsets and size asserted
// below. sizeof 0x98 (structs.csv / matched files), 0 virtual slots own, 1
// overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>
class CGameEffect;

class EffectGUIInfo : public SmartData::SmartObject
{
  public:
    virtual ~EffectGUIInfo(); // override slot 4, 0x006A9D00
    // virtual ~EffectGUIInfo();  // override slot 2 of the table at +8,
    // 0x006A9C50 (not declared: secondary table) virtual ~EffectGUIInfo();  //
    // override slot 1 of the table at +28, 0x006A9C30 (not declared: secondary
    // table) virtual ~EffectGUIInfo();  // override slot 0 of the table at +32,
    // 0x006A9C40 (not declared: secondary table)
    EffectGUIInfo();                          // 0x006A99F0
    void SyncFromEffect(CGameEffect *effect); // 0x006A4360

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        abilityId; // +0x58
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        remainingPercent; // +0x68
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        remainingTime; // +0x78
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        isConsideredHostile; // +0x88
};
