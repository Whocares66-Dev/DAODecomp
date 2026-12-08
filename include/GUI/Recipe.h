#pragma once
// Drafted by tools/gen_headers.py for GUI::Recipe: verify and fix; every line
// is from what matched files prove. sizeof 0x18C (structs.csv / matched files),
// 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>
#include "GUI/Ingredient.h"
namespace GUI
{
class Ingredient;
}

namespace GUI
{
class Recipe : public SmartData::SmartObject
{
  public:
    virtual ~Recipe(); // override slot 4, 0x00727450
    // virtual ~Recipe();  // override slot 2 of the table at +8, 0x00727280 (not
    // declared: secondary table) virtual ~Recipe();  // override slot 1 of the
    // table at +28, 0x00727260 (not declared: secondary table) virtual ~Recipe();
    // // override slot 0 of the table at +32, 0x00727270 (not declared: secondary
    // table)
    void AddIngredient(const ECBase::ECString *name, int count); // 0x007273C0
    Recipe(int id, unsigned type, unsigned skill, ECBase::ECString *name,
           const ECBase::ECString *product); // 0x00726BE0

    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a58; // +0x58
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a68; // +0x68
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a78; // +0x78
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a88; // +0x88
    SmartData::Attribute<ECBase::ECDynArray<Ingredient *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification>
        list; // +0xB0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aCC; // +0xCC
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aF4; // +0xF4
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a11C; // +0x11C
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a144; // +0x144
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a16C; // +0x16C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a17C; // +0x17C
};
} // namespace GUI
