// Candidate for 0x00638EB0 CCParty::ForScript_StorePartyInventory.

#include "ItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ItemIteratorHandle.h"  // verified class header (tools/adopt.py)
// Supplement the partial ItemLocation declaration with the inventory transfer
// member also declared in ItemPossessor.h.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); \
    static ItemMove MoveAllItems(ItemLocation* src, ItemLocation* dst)
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#undef MoveItemFindingPlace

namespace SmartData {
class Attribute {
public:

    unsigned int Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    ItemContainer** GetAddress_0xC();
};
}

class Stub {
public:
    void* GetAddress_0xC();
    void* CopyPointeeVfunc6Struct24(void* out);
};

__forceinline bool IteratorValid(const ItemIteratorHandle& it) { if (it.handle) { if (((ItemIteratorImpl*)it.handle)->IsValidBool()) return true; } return false; }
__forceinline CCItem* IteratorCurrent(const ItemIteratorHandle& it) { return it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0; }
__forceinline void IteratorNext(const ItemIteratorHandle& it) { if (it.handle) ((ItemIteratorImpl*)it.handle)->Next(); }
__forceinline unsigned int IteratorCurrentId(const ItemIteratorHandle& it) { return it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1; }

class Inventory { public: int pad0[2]; SmartData::Attribute backpack; };

class CCObject {
public:
    void SetObjectInteractive(unsigned char value);
};

class CCCreature : public CCObject { public: int pad0[0xbe0/4]; SmartData::Attribute inventory; };

class CCPlaceable : public CCObject { public: int pad0[0x678/4]; SmartData::Attribute inventory; };

struct PartyRecord {
    int pad0[6];
};

struct PartyStoredItem {
    PartyStoredItem(unsigned int a) : unk0(a), unk4(0), unk8(0) {}
    PartyStoredItem& operator=(PartyStoredItem x) { unk0=x.unk0; unk4=x.unk4; unk8=x.unk8; return *this; }
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
};

namespace std {
template<class K, class V> struct map {
    V& operator[](const K& key);
};
}

extern unsigned int g_inventoryFlags;
struct InventoryFlagsGuard { unsigned int saved; InventoryFlagsGuard() : saved(g_inventoryFlags) { g_inventoryFlags |= 0x100; } ~InventoryFlagsGuard() { g_inventoryFlags = saved; } };

class CCParty {
public:
    int pad0[1];
    SmartData::Attribute attr4;
    int pad8[(0x20c - 8) / 4];
    Inventory* inventory;
    int pad210[(0x434 - 0x210) / 4];
    std::map<unsigned int, PartyStoredItem> storedItems;
    void ForScript_StoreFollowerInventory(CCCreature* follower, CCPlaceable* target);
};

// FUNCTION: 0x00638EB0
void CCParty::ForScript_StoreFollowerInventory(CCCreature* follower, CCPlaceable* target)
{
    CCParty* self = this;
    if (follower != 0 && target != 0) {
        ItemContainer* container = *follower->inventory.GetAddress_0xC();
        ItemContainer* local88 = *target->inventory.GetAddress_0xC();
        {
            ItemIteratorHandle it(container);
            while (IteratorValid(it)) {
                CCItem* r = IteratorCurrent(it);
                if (r != 0) {
                    PartyRecord buf;
                    reinterpret_cast<Stub*>(&it)->CopyPointeeVfunc6Struct24(&buf);
                    unsigned int key;
                    key = IteratorCurrentId(it);
                    PartyStoredItem* __restrict item = &storedItems[key];
                    item->unk0 = ((SmartData::Attribute*)((char*)follower + 4))->Get();
                    item->unk4 = buf.pad0[2];
                    item->unk8 = buf.pad0[3];
                }
                IteratorNext(it);
            }
        }
        InventoryFlagsGuard guard;
        ItemLocation::MoveAllItems(reinterpret_cast<ItemLocation*>(container),
                                   reinterpret_cast<ItemLocation*>(local88));
        follower->inventory.NotifyObservers();
        target->inventory.NotifyObservers();
        target->SetObjectInteractive(1);

    }
}

