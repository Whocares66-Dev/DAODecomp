#include "Equipment.h"
#include <vector>
#include "ItemLocationKey.h"
#include "ItemMove.h"
#include "ItemLocation.h"
#include "SlotItemLocation.h"
#include "EquipmentSet.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "DirtyFlaggable.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "EquipmentItemIteratorImpl.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

class EquipmentSet;

template<> void Core::VectorBase::VectorRemoveValue<void*>(void** value) throw();

template<class T>
static __forceinline void RemoveRegistryValue(const T& value) throw() {
    DirtyFlaggable::s_registry.VectorRemoveValue<T>(const_cast<T*>(&value));
}

inline DirtyFlaggable::~DirtyFlaggable() {
    RemoveRegistryValue<void*>(this);
}

// From src/Game/0x00797100_Equipment_GetItemCount.cpp
// FUNCTION: 0x00797100
int Equipment::GetItemCount()
{
    return slots.ItemLocation::GetItemCount();
}

// From src/Game/0x00797660_Equipment_RemoveItem.cpp
// FUNCTION: 0x00797660
void Equipment::RemoveItem(CCItem* item)
{
    void* it = item;
    ItemLocationKey key = FindItemLocationOrInvalid((CCItem *)(it));
    if (key.slot != 0xff) {
        unsigned int active = activeWeaponSet.Get();
        unsigned int idx = key.set;
        if (idx == active) {
            slots.Remove((CCItem *)(it), -1);
            return;
        }
        weaponSets[idx].Remove((CCItem *)(it), -1);
    }
}

// FUNCTION: 0x00797740
EquipmentItemIteratorImpl* __fastcall Equipment_CreateIterator(Equipment* equipment, void*)
{
    return new EquipmentItemIteratorImpl(equipment);
}

// From src/Game/0x00797AA0_Equipment_AddAt.cpp
// FUNCTION: 0x00797AA0
void Equipment::AddAt(CCItem* item, const ItemLocationKey& location)
{
    unsigned int set = location.set;
    if (set >= (unsigned int)GetSetCount())
        set = activeWeaponSet.Get();
    unsigned int active = activeWeaponSet.Get();
    const ItemLocationKey& loc = location;
    if (set == active) {
        ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(loc.slot, set));
        slots.Add(item, key);
    } else {
        ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(loc.slot, set));
        weaponSets[set].Add(item, key);
    }
}

// From src/Game/0x007980B0_Equipment_Equipment.cpp
// FUNCTION: 0x007980B0
Equipment::~Equipment() {}

// From src/Game/0x00798150_Equipment_GetItemByIndex.cpp
// FUNCTION: 0x00798150
CCItem* Equipment::GetItemByIndex(unsigned int index)
{
    return (CCItem*)(slots.GetItemByIndex(index));
}
