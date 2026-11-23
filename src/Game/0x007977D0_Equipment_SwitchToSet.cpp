#include <DirtyFlaggable.h>

// Supplement the partial interfaces with the out-of-line members needed here.
// These are nonvirtual declarations; the shared fields and vtables are unchanged.
#define MoveItemFindingPlace(...) MoveItemFindingPlace(__VA_ARGS__); \
    CCItem* GetItemAt(const ItemLocationKey& key); \
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count); \
    static ItemMove TryAddItem(CCItem* item, ItemLocation* dest, const ItemLocationKey& key)
#include <ItemMove.h>
#undef MoveItemFindingPlace
#define handle handle; ItemLocationKey GetLocation()
#include <ItemIteratorHandle.h>
#undef handle
#include <ItemIteratorImpl.h>

class ContainerLocation : public ItemContainer {
public:
    int ownerId;
    ItemLocation* AsLocation() { return reinterpret_cast<ItemLocation*>(this); }
};
class IteratorAccess : public ItemIteratorHandle {
    __forceinline ItemIteratorImpl* Impl() const { return reinterpret_cast<ItemIteratorImpl*>(handle); }
public:
    __forceinline IteratorAccess(ItemContainer* c) : ItemIteratorHandle(c) {}
    __forceinline bool IsValid() const { if (handle) return Impl()->IsValidBool(); return false; }
    __forceinline void Next() { if (handle) Impl()->Next(); }
    __forceinline CCItem* Current() { if (handle) return Impl()->Current(); return 0; }
};

// These two scoped layouts reproduce VC8's stack slots for the iterator handles.
struct IteratorWorkspace {
    unsigned int pad0;
    IteratorAccess first;
    __forceinline IteratorWorkspace(ItemContainer* c) : first(c) {}
};
#pragma pack(push,1)
struct TargetIteratorWorkspace {
    IteratorAccess first;
    unsigned char pad4;
    __forceinline TargetIteratorWorkspace(ItemContainer* c) : first(c) {}
};
#pragma pack(pop)
extern unsigned int g_inventoryFlags;
struct InventoryFlagGuard {
    unsigned int saved;
    __forceinline InventoryFlagGuard(unsigned int flags) : saved(g_inventoryFlags) { g_inventoryFlags |= flags; }
    __forceinline ~InventoryFlagGuard() { g_inventoryFlags = saved; }
};
struct EquipmentSet : ContainerLocation { int unk8, unkC, unk10, unk14, unk18, unk1C; };
namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(T value);
    unsigned int unk4, unk8, unkC;
    T Get();
    T& GetReference();
};
}
class Inventory : public ContainerLocation {};
class CCCreature {
public:
    int pad0[0xbf0 / 4];
    SmartData::Attribute<Inventory*> inventory;
    bool Equip(CCItem* item, int slot, int set);
};
class Equipment : public ContainerLocation, public DirtyFlaggable {
public:
    SmartData::Attribute<unsigned int> activeWeaponSet;
    CCCreature* owner;
    int pad24[8];
    ECBase::ECDynArray<EquipmentSet> weaponSets;
    bool switching;
    int GetSetCount();
    void SwitchToSet(unsigned int setIndex);
};

// FUNCTION: 0x007977D0
void Equipment::SwitchToSet(unsigned int setIndex)
{
    if (setIndex < (unsigned int)GetSetCount()) {
        if (setIndex != activeWeaponSet.Get()) {
            switching = true;
            InventoryFlagGuard guard(0x202);
            {
                IteratorWorkspace workspace(&weaponSets[setIndex]);
                IteratorAccess& it = workspace.first;
                while (it.IsValid()) {
                    CCItem* equipped = AsLocation()->GetItemAt(it.GetLocation());
                    if (equipped != 0) {
                        ItemLocation::RemoveItemFromItsLocation(equipped, -1);
                        EquipmentSet* previousSet = &weaponSets[activeWeaponSet.Get()];
                        ItemLocation::TryAddItem(equipped, previousSet->AsLocation(), it.GetLocation());
                    }
                    it.Next();
                }
            }
            {
                TargetIteratorWorkspace destination(&weaponSets[setIndex]);
                IteratorAccess& target = destination.first;
                while (target.IsValid()) {
                    CCItem* item = target.Current();
                    if (item != 0) {
                        bool ok = owner->Equip(item, target.GetLocation().tail.slot, target.GetLocation().tail.set);
                        if (!ok) {
                            InventoryFlagGuard innerGuard(0x10);
                            ItemLocation::MoveItemFindingPlace(item, reinterpret_cast<ItemLocation*>(owner->inventory.GetReference()));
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
