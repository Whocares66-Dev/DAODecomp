#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"

namespace GUI
{
// Allocated size 0x100 (0x007273E4).
class Ingredient : public SmartData::SmartObject
{
  public:
    // The implicit destructor (0x00726200) leaves the derived vtable pointers untouched.
    Ingredient(const ECBase::ECString &name, int count); // 0x00725E70

    ECBase::ECString tag; // +0x58 (~Ingredient 0x00726200 destroys it with the pool string
                          // destructor 0x004C0DB0, as Attribute<ECString> 0x00403310 does)
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        displayName; // +0x74
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        icon; // +0x9C
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        need; // +0xC4
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        have;                // +0xD4
    ECBase::ECString nameE4; // +0xE4 (destroyed by 0x004C0DB0)
};
} // namespace GUI
