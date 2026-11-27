#include "Equipment.h"
#include "CRules.h"
#include "CCCreature.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Template.h"
#include "CCItem.h"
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

extern CRules* g_rules;

template<> EquipmentSet& ECBase::ECDynArray<EquipmentSet>::operator[](unsigned int index);

template<> void Core::VectorBase::VectorRemoveValue<void*>(void** value) throw();

template<class T>
static __forceinline void RemoveRegistryValue(const T& value) throw() {
    DirtyFlaggable::s_registry.VectorRemoveValue<T>(const_cast<T*>(&value));
}

inline DirtyFlaggable::~DirtyFlaggable() {
    RemoveRegistryValue<void*>(this);
}

// FUNCTION: 0x007970D0
bool Equipment::CanAdd(CCItem* item, const ItemLocationKey& location)
{
    if (owner != 0) {
        int slot = location.slot;
        return owner->CanEquipItemInSlot(item, slot, 0);
    }
    return false;
}

// From src/Game/0x00797100_Equipment_GetItemCount.cpp
// FUNCTION: 0x00797100
int Equipment::GetItemCount()
{
    return slots.ItemLocation::GetItemCount();
}

// FUNCTION: 0x007973A0
bool Equipment::SameKey(const ItemLocationKey& current, const ItemLocationKey& requested) const
{
    unsigned int a = current.set, b, c;
    bool equal;
    if (a == 0xffffffff) {
        b = const_cast<Equipment*>(this)->activeWeaponSet.Get();
        if ((unsigned int)requested.set != b) goto other;
        goto same;
    } else {
other:
        b = requested.set;
        if (b == 0xffffffff) {
            c = const_cast<Equipment*>(this)->activeWeaponSet.Get();
            if (a == c) goto same;
        }
        equal = (a == b);
        goto done;
    }
same:
    equal = true;
done:
    return current.slot == requested.slot && equal;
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
        weaponSets.GetOrDefault(idx)->Remove((CCItem *)(it), -1);
    }
}

// FUNCTION: 0x00797700
void Equipment::Save(Gff4::BlockRef* saveStruct)
{
    if (saveStruct->block != 0) {
        unsigned int value = activeWeaponSet.Get();
        saveStruct->SetUInt32(0x3f5a, &value);
        ItemLocation::SaveItemList(saveStruct, 0x3f5b);
    }
}

// FUNCTION: 0x00797740
void* Equipment::CreateIterator()
{
    return new EquipmentItemIteratorImpl(this);
}

// FUNCTION: 0x007977B0
int Equipment::GetSetCount()
{
    return weaponSets.InlineSize();
}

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
        weaponSets.GetOrDefault(set)->Add(item, key);
    }
}

// FUNCTION: 0x00797B80
unsigned char Equipment::ContainsItem(void* item)
{
    if ((unsigned char)slots.ContainsItemOrFalse(item)) return true;
    unsigned int i = 0;
    while (i < weaponSets.InlineSize()) {
        if ((unsigned char)weaponSets.GetOrDefault(i)->ContainsItemOrFalse(item)) return true;
        ++i;
    }
    return false;
}

// FUNCTION: 0x00797C00
CCItem* Equipment::GetItemAtLocation(const ItemLocationKey& location)
{
    unsigned int idx = location.set;
    if (idx >= (unsigned int)GetSetCount()) idx = activeWeaponSet.Get();
    if (idx == activeWeaponSet.Get()) return slots.ItemLocation::GetItemAt(location);
    return weaponSets.GetOrDefault(idx)->ItemIn(location.slot);
}

// FUNCTION: 0x00797D10
void Equipment::OnItemAdded(void* event)
{
    CCCreature* creature = owner;
    if (creature != 0) {
        const ItemMove* move = static_cast<const ItemMove*>(event);
        unsigned int set = move->key.set;
        if (set >= (unsigned int)GetSetCount())
            set = activeWeaponSet.Get();
        if (set == activeWeaponSet.Get()) {
            if (move->itemChanged == 0)
                creature->OnItemEquipped(move->item, move->key.slot);
        } else if (set < (unsigned int)GetSetCount()) {
            move->item->location = &weaponSets[set];
        }

        int ammo = 0;
        g_rules->GetInt(6, move->item->baseItemRow, 0xe6203b7e, &ammo);
        if (ammo != 0) {
            ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(2, set));
            CCItem* item = GetItemAt(key);
            if (item == 0 || item->baseItemRow != ammo)
                owner->MakeAmmunition(ammo, move->item, set);
        }
    }
    dirty = true;
}

// FUNCTION: 0x00797E20
void Equipment::OnItemRemoved(void* event)
{
    CCCreature* creature = owner;
    if (creature != 0) {
        const ItemMove* move = static_cast<const ItemMove*>(event);
        unsigned int set = move->key.set;
        if (set >= (unsigned int)GetSetCount())
            set = activeWeaponSet.Get();
        if (set == activeWeaponSet.Get() && move->itemChanged == 0)
            creature->OnItemUnequipped(move->item, move->key.slot);

        int ammo = 0;
        g_rules->GetInt(6, move->item->baseItemRow, 0xe6203b7e, &ammo);
        if (ammo != 0)
            owner->DestroyMadeAmmo(set);
    }
    dirty = true;
}

// FUNCTION: 0x00797F70
void Equipment::Load(Gff4::BlockRef* saveStruct)
{
    if (saveStruct->block != 0) {
        unsigned int value = activeWeaponSet.Get();
        activeWeaponSet.Set(saveStruct->GetRawDword(0x3f5a, &value));
        ItemLocation::LoadItemList(saveStruct, 0x3f5b);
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

// FUNCTION: 0x007982C0
void Equipment::SaveSchema(void* builder, int itemListField)
{
    Gff4::Template* t = static_cast<Gff4::Template*>(builder);
    t->AddField(0x3f5a, static_cast<Gff4::FieldType>(4));
    ItemLocation::AddItemListToSchema(t, reinterpret_cast<Gff4::RootedFile*>(itemListField), 0x3f5b);
}
