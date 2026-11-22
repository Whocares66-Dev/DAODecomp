// Verified declarations extended locally: shared headers omit the methods used here.
#include <DirtyFlaggable.h>
class CCItem;
struct ItemLocationKey;
#include <ItemIteratorImpl.h>
class ItemIterator;
class ItemContainer {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual ItemIterator* CreateIterator();
};


#include <LocString.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
class CCItem;
namespace ECBase {
template<class T> struct ECDynArray {
    void* unk0; T* first; T* last; void* unk1;
    void* operator=(void* other);
    void Clear(bool);
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& at(unsigned int n) { if (!(n < Size())) _invalid_parameter_noinfo(); return *(first + n); }
    T& operator[](unsigned int i) { if (i < Size()) return at(i); return s_default; }
};
}
namespace std {
template<class T> struct vector : ECBase::ECDynArray<T> {
    vector() {}
    vector(unsigned int count);
    vector(const vector& other);
    using ECBase::ECDynArray<T>::operator=;
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}
struct KeyHead { int index; int group; KeyHead() { index = 0; group = 0; } };
struct KeyTail { int slot; int set; int field10; int field14; KeyTail() { slot = 0xff; set = -1; field10 = -1; field14 = -1; } };
struct ItemLocationKey { KeyHead head; KeyTail tail; };
#define V(n) virtual void v##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)
class CCItem { public: V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9) V(100) V(101) virtual void ForScript_DestroyObject(int); };
class ItemLocation;
class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<CCItem*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    void* operator=(void* other);
    ItemMove(const ItemMove& other);
    ~ItemMove();
    ItemMove();
    void DestroyDisplacedItems();
    void MoveItemsTo(ItemLocation* holder);
};
class ItemLocation : public ItemContainer {
public:
    int ownerId;
    CCItem* GetItemAt(const ItemLocationKey& key);
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count);
    static ItemMove TryAddItem(CCItem* item, ItemLocation* dest, const ItemLocationKey& location);
    static ItemMove MoveItemFindingPlace(CCItem* item, ItemLocation* dest);
};
class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemLocationKey GetLocation();
    __forceinline bool IsValid() const { if (handle) return handle->IsValid(); return false; }
    __forceinline void Next() { if (handle) handle->Next(); }
    __forceinline CCItem* Current() { if (handle) return handle->Current(); return 0; }
    ItemIteratorImpl* handle;
};


// These two scoped layouts reproduce VC8's stack slots for the iterator handles.
struct IteratorWorkspace {
    unsigned int pad0;
    ItemIteratorHandle first;
    __forceinline IteratorWorkspace(ItemContainer* c) : first(c) {}
};
#pragma pack(push,1)
struct TargetIteratorWorkspace {
    ItemIteratorHandle first;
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
struct EquipmentSet : ItemLocation { int unk8, unkC, unk10, unk14, unk18, unk1C; };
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
class Inventory : public ItemLocation {};
class CCCreature {
public:
    int pad0[0xbf0 / 4];
    SmartData::Attribute<Inventory*> inventory;
    bool Equip(CCItem* item, int slot, int set);
};
class Equipment : public ItemLocation, public DirtyFlaggable {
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
                ItemIteratorHandle& it = workspace.first;
                while (it.IsValid()) {
                    CCItem* equipped = ItemLocation::GetItemAt(it.GetLocation());
                    if (equipped != 0) {
                        ItemLocation::RemoveItemFromItsLocation(equipped, -1);
                        EquipmentSet* previousSet = &weaponSets[activeWeaponSet.Get()];
                        ItemLocation::TryAddItem(equipped, previousSet, it.GetLocation());
                    }
                    it.Next();
                }
            }
            {
                TargetIteratorWorkspace destination(&weaponSets[setIndex]);
                ItemIteratorHandle& target = destination.first;
                while (target.IsValid()) {
                    CCItem* item = target.Current();
                    if (item != 0) {
                        bool ok = owner->Equip(item, target.GetLocation().tail.slot, target.GetLocation().tail.set);
                        if (!ok) {
                            InventoryFlagGuard innerGuard(0x10);
                            ItemLocation::MoveItemFindingPlace(item, owner->inventory.GetReference());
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
