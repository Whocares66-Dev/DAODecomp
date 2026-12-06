// The original translation unit of the object 0x007970D0..0x00798DB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "ItemIteratorHandle.h"
#include "Equipment.h"
#include "CRules.h"
#include "CCCreature.h"
#include "CreatureAbilities.h"
#include "CClientOptions.h"
#include "CodexEntry.h"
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
#include "Inventory.h"
#include "DirtyFlaggableInline.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

extern CRules *g_rules;

extern unsigned int g_inventoryFlags;

namespace
{
class IteratorAccess : public ItemIteratorHandle
{
    __forceinline ItemIteratorImpl *Impl() const
    {
        return reinterpret_cast<ItemIteratorImpl *>(handle);
    }

  public:
    __forceinline IteratorAccess(ItemLocation *c) : ItemIteratorHandle(c)
    {
    }
    __forceinline bool IsValid() const
    {
        if (handle)
            return Impl()->IsValidBool();
        return false;
    }
    __forceinline void Next()
    {
        if (handle)
            Impl()->Next();
    }
    __forceinline CCItem *Current()
    {
        if (handle)
            return Impl()->Current();
        return 0;
    }
};

// These two scoped layouts reproduce VC8's stack slots for the iterator
// handles.
struct IteratorWorkspace
{
    unsigned int pad0;
    IteratorAccess first;
    __forceinline IteratorWorkspace(ItemLocation *c) : first(c)
    {
    }
};

#pragma pack(push, 1)

struct TargetIteratorWorkspace
{
    IteratorAccess first;
    unsigned char pad4;
    __forceinline TargetIteratorWorkspace(ItemLocation *c) : first(c)
    {
    }
};

#pragma pack(pop)

struct InventoryFlagGuard
{
    unsigned int saved;
    __forceinline InventoryFlagGuard(unsigned int flags) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~InventoryFlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

} // namespace

#include "Math/Vector3.h"
#include "SlotItemIteratorImpl.h"
#include "dao_vc8_intrin.h"

typedef Map<unsigned int, CCItem *> SlotMap;

typedef SlotMap::Tree SlotEntries;

typedef SlotEntries::_Mybase SlotTree;

struct SlotSearch
{
    SlotEntries::const_iterator it;
    bool valid;
};

static __forceinline CCItem *const &CurrentItem(const SlotSearch &current, const SlotItemLocation *owner)
{
    return current.valid ? current.it->second : owner->slots.defaultValue;
}

static __forceinline const unsigned int &CurrentSlot(const SlotSearch &current, const SlotItemLocation *owner)
{
    return current.valid ? current.it->first : owner->slots.key;
}

template __declspec(noinline) SlotTree::iterator SlotTree::erase(SlotTree::iterator, SlotTree::iterator);

template <> void ECBase::ECDynArray<void *>::RemoveValue(void *const &value) throw();

template <class T> static __forceinline void RemoveRegistryValue(const T &value) throw()
{
    DirtyFlaggable::s_registry.RemoveValue(value);
}

void __cdecl _invalid_parameter_noinfo();

static __forceinline ItemLocation *EqSet0Arg(Equipment *eq)
{
    if (eq->weaponSets.RawFirstRef() != 0)
    {
        int cnt = (eq->weaponSets.RawLastRef() - eq->weaponSets.RawFirstRef());
        if (cnt != 0)
        {
            if (!((unsigned)cnt > 0))
                _invalid_parameter_noinfo();
            return (ItemLocation *)eq->weaponSets.RawFirstRef();
        }
    }
    return (ItemLocation *)&ECBase::ECDynArray<EquipmentSet>::s_default;
}

static __forceinline ItemLocation *EqSet1Arg(Equipment *eq)
{
    EquipmentSet *b = eq->weaponSets.RawFirstRef();
    if (b && (unsigned)(eq->weaponSets.RawLastRef() - b) > 1)
    {
        unsigned n = eq->weaponSets.RawLastRef() - b;
        if (!(1 < n))
            _invalid_parameter_noinfo();
        return (ItemLocation *)(eq->weaponSets.RawFirstRef() + 1);
    }
    return (ItemLocation *)&ECBase::ECDynArray<EquipmentSet>::s_default;
}

ECBase::ECDynArray<void *> DirtyFlaggable::s_registry;

// FUNCTION: 0x007970D0
bool Equipment::CanAdd(CCItem *item, const ItemLocationKey &location)
{
    if (owner != 0)
    {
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

// From
// src/Game/0x00797110_EquipmentItemIteratorImpl_EquipmentItemIteratorImpl.cpp
// FUNCTION: 0x00797110
EquipmentItemIteratorImpl::~EquipmentItemIteratorImpl()
{
}

// From src/Game/0x00797180_EquipmentItemIteratorImpl_IsValid.cpp
// FUNCTION: 0x00797180
bool EquipmentItemIteratorImpl::IsValid()
{
    return liveSlots.IsValid() || set0.IsValid() || set1.IsValid();
}

// From src/Game/0x007971D0_EquipmentItemIteratorImpl_Current.cpp
// FUNCTION: 0x007971D0
CCItem *EquipmentItemIteratorImpl::Current()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = liveSlots;
        if (p == 0)
        {
            return 0;
        }
        return p->Current();
    }
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set0;
        if (p == 0)
        {
            return 0;
        }
        return p->Current();
    }
    p = set1;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set1;
        if (p != 0)
        {
            return p->Current();
        }
    }
    return 0;
}

// From src/Game/0x00797240_EquipmentItemIteratorImpl_CurrentId.cpp
// FUNCTION: 0x00797240
int EquipmentItemIteratorImpl::CurrentId()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = liveSlots;
        if (p == 0)
        {
            return -1;
        }
        return p->CurrentId();
    }
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set0;
        if (p == 0)
        {
            return -1;
        }
        return p->CurrentId();
    }
    p = set1;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set1;
        if (p != 0)
        {
            return p->CurrentId();
        }
    }
    return -1;
}

// From src/Game/0x007972B0_EquipmentItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007972B0
ItemLocationKey EquipmentItemIteratorImpl::CurrentLocation()
{
    int storage[6];
    ItemLocationKey *temp = (ItemLocationKey *)storage;
    int slot;
    if (liveSlots.IsValid())
    {
        slot = liveSlots.CurrentLocation(temp)->slot;
    }
    else if (set0.IsValid())
    {
        ItemLocationKeySlotSet ss;
        ss.slot = set0.CurrentLocation(temp)->slot;
        ss.set = 0;
        return ItemLocationKey((__int64)0, ss);
    }
    else if (set1.IsValid())
    {
        ItemLocationKeySlotSet ss;
        ss.slot = set1.CurrentLocation(temp)->slot;
        ss.set = 1;
        return ItemLocationKey((__int64)0, ss);
    }
    else
    {
        slot = 0xff;
    }
    ItemLocationKeySlotSet ss;
    ss.slot = slot;
    ss.set = -1;
    return ItemLocationKey((__int64)0, ss);
}

// FUNCTION: 0x007973A0
bool Equipment::SameKey(const ItemLocationKey &current, const ItemLocationKey &requested) const
{
    unsigned int a = current.set, b, c;
    bool equal;
    if (a == 0xffffffff)
    {
        b = const_cast<Equipment *>(this)->activeWeaponSet.Get();
        if ((unsigned int)requested.set != b)
            goto other;
        goto same;
    }
    else
    {
    other:
        b = requested.set;
        if (b == 0xffffffff)
        {
            c = const_cast<Equipment *>(this)->activeWeaponSet.Get();
            if (a == c)
                goto same;
        }
        equal = (a == b);
        goto done;
    }
same:
    equal = true;
done:
    return current.slot == requested.slot && equal;
}

// FUNCTION: 0x00797410
unsigned int Equipment::GetActiveWeaponSet()
{
    return activeWeaponSet.Get();
}

// FUNCTION: 0x00797420
ItemLocationKey SlotItemLocation::PositionToLocation(void *position)
{
    const Vector3 &point = *static_cast<const Vector3 *>(position);
    unsigned int slot = static_cast<unsigned int>(point.x);
    unsigned int set = static_cast<unsigned int>(point.y);
    return ItemLocationKey(0, 0, ItemLocationKeySlotSet(slot, set));
}

// FUNCTION: 0x00797490
void *SlotItemLocation::LocationToPosition(void *outPosition, void *record)
{
    Vector3 *__restrict out = static_cast<Vector3 *>(outPosition);
    const ItemLocationKey &location = *static_cast<const ItemLocationKey *>(record);
    out->x = static_cast<float>(location.slot);
    unsigned int set = location.set;
    out->y = static_cast<float>(set);
    out->z = 0.0f;
    return outPosition;
}

// FUNCTION: 0x007974D0 ECBase::ECDynArray<EquipmentSet>::operator[]
template __declspec(noinline) EquipmentSet &ECBase::ECDynArray<EquipmentSet>::operator[](unsigned int index);

// From
// src/Game/0x00797510_EquipmentItemIteratorImpl_EquipmentItemIteratorImpl.cpp
// FUNCTION: 0x00797510
EquipmentItemIteratorImpl::EquipmentItemIteratorImpl(Equipment *eq)
    : liveSlots((ItemLocation *)(&eq->slots)), set0(EqSet0Arg(eq)), set1(EqSet1Arg(eq))
{
}

// From src/Game/0x007975F0_EquipmentItemIteratorImpl_Next.cpp
// FUNCTION: 0x007975F0
void EquipmentItemIteratorImpl::Next()
{
    ItemIteratorImpl *p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = liveSlots;
        if (p == 0)
        {
            return;
        }
        p->Next();
        return;
    }
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set0;
        if (p == 0)
        {
            return;
        }
        p->Next();
        return;
    }
    p = set1;
    if (p != 0 && (unsigned char)p->IsValid())
    {
        p = set1;
        if (p != 0)
        {
            p->Next();
        }
        return;
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EquipmentItemIteratorImpl::Previous()
{
}

// From src/Game/0x00797660_Equipment_RemoveItem.cpp
// FUNCTION: 0x00797660
void Equipment::RemoveItem(CCItem *item)
{
    void *it = item;
    ItemLocationKey key = FindItemLocationOrInvalid((CCItem *)(it));
    if (key.slot != 0xff)
    {
        unsigned int active = activeWeaponSet.Get();
        _ReadWriteBarrier();
        unsigned int idx = key.set;
        if (idx == active)
        {
            slots.Remove((CCItem *)(it), -1);
            return;
        }
        weaponSets.GetOrDefault(idx)->Remove((CCItem *)(it), -1);
    }
}

// FUNCTION: 0x00797700
void Equipment::Save(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block != 0)
    {
        unsigned int value = activeWeaponSet.Get();
        saveStruct->SetUInt32(0x3f5a, &value);
        ItemLocation::SaveItemList(saveStruct, 0x3f5b);
    }
}

// FUNCTION: 0x00797740
void *Equipment::CreateIterator()
{
    return new EquipmentItemIteratorImpl(this);
}

// FUNCTION: 0x007977B0
int Equipment::GetSetCount()
{
    return weaponSets.InlineSize();
}

// FUNCTION: 0x007977D0
void Equipment::SwitchToSet(unsigned int setIndex)
{
    if (setIndex < (unsigned int)GetSetCount())
    {
        if (setIndex != activeWeaponSet.Get())
        {
            switching = true;
            InventoryFlagGuard guard(0x202);
            {
                IteratorWorkspace workspace(reinterpret_cast<ItemLocation *>(weaponSets.GetOrDefault(setIndex)));
                IteratorAccess &it = workspace.first;
                while (it.IsValid())
                {
                    CCItem *equipped = ItemLocation::GetItemAt(it.GetLocation());
                    if (equipped != 0)
                    {
                        ItemLocation::RemoveItemFromItsLocation(equipped, -1);
                        EquipmentSet *previousSet = weaponSets.GetOrDefault(activeWeaponSet.Get());
                        ItemLocation::TryAddItem(equipped, previousSet, it.GetLocation());
                    }
                    it.Next();
                }
            }
            {
                TargetIteratorWorkspace destination(
                    reinterpret_cast<ItemLocation *>(weaponSets.GetOrDefault(setIndex)));
                IteratorAccess &target = destination.first;
                while (target.IsValid())
                {
                    CCItem *item = target.Current();
                    if (item != 0)
                    {
                        unsigned char ok = owner->Equip(item, target.GetLocation().slot, target.GetLocation().set);
                        if (!ok)
                        {
                            InventoryFlagGuard innerGuard(0x10);
                            ItemLocation::MoveItemFindingPlace(item, *owner->inventory.GetValueAddress());
                        }
                    }
                    target.Next();
                }
            }
            switching = false;
            activeWeaponSet.Set(setIndex);
        }
    }
}

// FUNCTION: 0x00797AA0
void Equipment::AddAt(CCItem *item, const ItemLocationKey &location)
{
    unsigned int set = location.set;
    if (set >= (unsigned int)GetSetCount())
        set = activeWeaponSet.Get();
    unsigned int active = activeWeaponSet.Get();
    const ItemLocationKey &loc = location;
    if (set == active)
    {
        ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(loc.slot, set));
        slots.Add(item, key);
    }
    else
    {
        ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(loc.slot, set));
        weaponSets.GetOrDefault(set)->Add(item, key);
    }
}

// FUNCTION: 0x00797B80
unsigned char Equipment::ContainsItem(void *item)
{
    if ((unsigned char)slots.ContainsItemOrFalse(item))
        return true;
    unsigned int i = 0;
    while (i < weaponSets.InlineSize())
    {
        if ((unsigned char)weaponSets.GetOrDefault(i)->ContainsItemOrFalse(item))
            return true;
        ++i;
    }
    return false;
}

// FUNCTION: 0x00797C00
CCItem *Equipment::GetItemAtLocation(const ItemLocationKey &location)
{
    unsigned int idx = location.set;
    if (idx >= (unsigned int)GetSetCount())
        idx = activeWeaponSet.Get();
    if (idx == activeWeaponSet.Get())
        return slots.ItemLocation::GetItemAt(location);
    return weaponSets.GetOrDefault(idx)->ItemIn(location.slot);
}

// FUNCTION: 0x00797C80
ItemLocationKey *Equipment::FindItemLocation(ItemLocationKey *out, CCItem *item)
{
    // Forward the caller's result buffer through VC8's hidden return parameter.
    typedef ItemLocationKey *(ItemLocation::*FindLocation)(ItemLocationKey *, CCItem *);
    FindLocation findLocation = reinterpret_cast<FindLocation>(&ItemLocation::FindItemLocationOrInvalid);
    (slots.*findLocation)(out, item);
    if (out->slot != 0xff)
    {
        out->set = activeWeaponSet.Get();
        return out;
    }
    for (unsigned int i = 0; i < weaponSets.InlineSize(); ++i)
    {
        int slot = weaponSets.GetOrDefault(i)->GetSlotOfItem(item);
        if (slot != 0xff)
        {
            out->slot = slot;
            out->set = i;
        }
    }
    return out;
}

// FUNCTION: 0x00797D10
void Equipment::OnItemAdded(void *event)
{
    CCCreature *creature = owner;
    if (creature != 0)
    {
        const ItemMove *move = static_cast<const ItemMove *>(event);
        unsigned int set = move->key.set;
        if (set >= (unsigned int)GetSetCount())
            set = activeWeaponSet.Get();
        if (set == activeWeaponSet.Get())
        {
            if (move->itemChanged == 0)
                creature->OnItemEquipped(move->item, move->key.slot);
        }
        else if (set < (unsigned int)GetSetCount())
        {
            move->item->location = &weaponSets[set];
        }

        int ammo = 0;
        g_rules->GetInt(6, move->item->baseItemRow, 0xe6203b7e, &ammo);
        if (ammo != 0)
        {
            ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(2, set));
            CCItem *item = GetItemAt(key);
            if (item == 0 || item->baseItemRow != ammo)
                owner->MakeAmmunition(ammo, move->item, set);
        }
    }
    dirty = true;
}

// FUNCTION: 0x00797E20
void Equipment::OnItemRemoved(void *event)
{
    CCCreature *creature = owner;
    if (creature != 0)
    {
        const ItemMove *move = static_cast<const ItemMove *>(event);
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

// FUNCTION: 0x00797EC0
ItemLocationKey Equipment::FindLocationFor(CCItem *volatile item)
{
    ItemLocationKey key((UninitializedItemLocationKey()));
    unsigned weaponSet;
    if (owner)
    {
        unsigned slot = 0;
        bool found = false;
        while (!found && slot < slots.slots.entries.size())
        {
            CCItem *equippedItem = slots.ItemIn(slot);
            if (equippedItem && equippedItem->irremovable.Get())
            {
                if (slot == 0 && equippedItem->IsTwoHanded())
                    ++slot;
            }
            else if (owner->CanEquipItemInSlot(item, slot, 0))
            {
                found = true;
                continue;
            }
            ++slot;
        }
        if (found)
        {
            weaponSet = activeWeaponSet.Get();
            key.slot = slot;
            goto done;
        }
    }
    // VC8 coalesces these initializations into one register store.
    {
        unsigned *field = &key.slot;
        for (int i = 0; i < 2; ++i)
            *field = 0xff;
        key.slot = 0xff;
    }
    weaponSet = -1;
done:
    key.set = weaponSet;
    key.index = 0;
    key.group = 0;
    int defaults[2];
    memset(defaults, -1, sizeof(defaults));
    int ItemLocationKeyTail::*const fields[] = {&ItemLocationKeyTail::reserved10, &ItemLocationKeyTail::reserved14};
    for (int i = 1; i >= 0; --i)
        key.*fields[i] = defaults[i];
    return key;
}

// FUNCTION: 0x00797F70
void Equipment::Load(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block != 0)
    {
        unsigned int value = activeWeaponSet.Get();
        activeWeaponSet.Set(saveStruct->GetRawDword(0x3f5a, &value));
        ItemLocation::LoadItemList(saveStruct, 0x3f5b);
    }
}

// From src/Game/0x00798040_DirtyFlaggable_DirtyFlaggable.cpp
// FUNCTION: 0x00798040
inline DirtyFlaggable::~DirtyFlaggable()
{
    RemoveRegistryValue<void *>(this);
}

// From src/Game/0x007980B0_Equipment_Equipment.cpp
// FUNCTION: 0x007980B0
Equipment::~Equipment()
{
}

// From src/Game/0x00798150_Equipment_GetItemByIndex.cpp
// FUNCTION: 0x00798150
CCItem *Equipment::GetItemByIndex(unsigned int index)
{
    return (CCItem *)(slots.GetItemByIndex(index));
}

// From src/Game/0x00798190_Equipment_GetStoredItemIds.cpp
// operator[] is a call in this file's other functions; here it is inline
static __forceinline EquipmentSet &WeaponSetAt(ECBase::ECDynArray<EquipmentSet> &sets, unsigned int i)
{
    if (i < sets.size())
        return sets.CheckedAt(i);
    return ECBase::ECDynArray<EquipmentSet>::s_default;
}

// The exe inlines the int vector's push_back here (insert 0x006F1160); the
// unsigned int vector's push_back is declared out of line for other users.
// FUNCTION: 0x00798190
void Equipment::GetStoredItemIds(std::vector<unsigned int> &ids)
{
    int setCount = weaponSets.size();
    for (int setIndex = 0; setIndex < setCount; ++setIndex)
    {
        int slotCount = WeaponSetAt(weaponSets, setIndex).slots.entries.size();
        for (int slot = 0; slot < slotCount; ++slot)
        {
            CCItem *item = WeaponSetAt(weaponSets, setIndex).GetItemByIndex(slot);
            if (item != 0)
            {
                reinterpret_cast<std::vector<int> &>(ids).push_back(item->CGameObject_data.Get());
            }
        }
    }
}

// FUNCTION: 0x007982C0
void Equipment::SaveSchema(void *builder, int itemListField)
{
    Gff4::Template *t = static_cast<Gff4::Template *>(builder);
    t->AddField(0x3f5a, static_cast<Gff4::FieldType>(4));
    ItemLocation::AddItemListToSchema(t, reinterpret_cast<Gff4::RootedFile *>(itemListField), 0x3f5b);
}

// FUNCTION: 0x00798410
SlotItemLocation::SlotItemLocation(const SlotItemLocation &source)
    : ItemLocation(source), slots(source.slots), noSlot(source.noSlot)
{
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool SlotItemLocation::vf1C()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue_8 (0x00821560)
bool SlotItemLocation::CanAdd(CCItem *, ItemLocationKey const &)
{
    return 1;
}

// the exe folds this trivial body with Stub::GetDword_0x10 (0x0041F050)
int SlotItemLocation::GetItemCount()
{
    return static_cast<int>(slots.entries.size());
}

// From src/Game/0x00798C60_Equipment_Equipment.cpp

template __declspec(noinline) void std::vector<EquipmentSet>::resize(size_type count);

static __forceinline void *OwnerIdOf(CCCreature *o)
{
    void *id = (void *)o->CGameObject_data.Get();
    return id;
}

// FUNCTION: 0x00798C60
Equipment::Equipment(CCCreature *ownerObj)
    : ItemLocation(ownerObj->CGameObject_data.Get()), activeWeaponSet(0u), owner(ownerObj),
      slots(OwnerIdOf(ownerObj), 0xff), weaponSets(0), switching(false)
{
    SmartData::Attribute<unsigned int> *attr = &ownerObj->CGameObject_data;
    unsigned int i = 0;
    do
    {
        slots.AddSlot(i);
        ++i;
    } while (i < 20);
    weaponSets.std::vector<EquipmentSet>::resize(2);
    int j = 0;
    do
    {
        unsigned int v = attr->Get();
        weaponSets.GetOrDefault(j)->SetOwnerId(v);
        ++j;
    } while (j < 2);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Equipment::vf1C()
{
    return 1;
}

// ICF-folded with SlotItemLocation::PositionToLocation (0x00797420)
ItemLocationKey Equipment::PositionToLocation(void *position)
{
    const Vector3 &point = *static_cast<const Vector3 *>(position);
    unsigned int slot = static_cast<unsigned int>(point.x);
    unsigned int set = static_cast<unsigned int>(point.y);
    return ItemLocationKey(0, 0, ItemLocationKeySlotSet(slot, set));
}

// ICF-folded with SlotItemLocation::LocationToPosition (0x00797490)
void *Equipment::LocationToPosition(void *outPosition, void *record)
{
    Vector3 *__restrict out = static_cast<Vector3 *>(outPosition);
    const ItemLocationKey &location = *static_cast<const ItemLocationKey *>(record);
    out->x = static_cast<float>(location.slot);
    unsigned int set = location.set;
    out->y = static_cast<float>(set);
    out->z = 0.0f;
    return outPosition;
}
