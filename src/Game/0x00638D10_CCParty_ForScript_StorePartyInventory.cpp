// Candidate for 0x00638D10 CCParty::ForScript_StorePartyInventory.

class ItemContainer;
class CCItem;
class ItemMove;
class CCObject;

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

// Stand-in with the virtual slots used by the handle's item (slot 3, 4, 5 read; slot 1 advances).
class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual CCItem* Current();
    virtual unsigned int CurrentId();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    __forceinline bool Valid() { if (handle) { if (handle->IsValid()) return true; } return false; }
    __forceinline CCItem* Current() { return handle ? handle->Current() : 0; }
    __forceinline void Next() { if (handle) handle->Next(); }
    __forceinline unsigned int CurrentId() { return handle ? handle->CurrentId() : -1; }
    ItemIteratorImpl* handle;
};

class ItemMove {
public:
    int pad0[0x60 / 4];
    ~ItemMove();
};

class ItemLocation {
public:
    static ItemMove MoveAllItems(ItemContainer* src, ItemContainer* dst);
};

class Inventory { public: int pad0[2]; SmartData::Attribute backpack; };

class CCObject {
public:
    void SetObjectInteractive(unsigned char value);
};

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
    void ForScript_StorePartyInventory(CCPlaceable* target);
};

// FUNCTION: 0x00638D10
void CCParty::ForScript_StorePartyInventory(CCPlaceable* target)
{
    CCParty* self = this;
    if (target != 0) {
        ItemContainer* container = *self->inventory->backpack.GetAddress_0xC();
        ItemContainer* local88 = *target->inventory.GetAddress_0xC();
        {
            ItemIteratorHandle it(container);
            while (it.Valid()) {
                CCItem* r = it.Current();
                if (r != 0) {
                    PartyRecord buf;
                    reinterpret_cast<Stub*>(&it)->CopyPointeeVfunc6Struct24(&buf);
                    unsigned int key;
                    key = it.CurrentId();
                    PartyStoredItem& item = storedItems[key];
                    item = PartyStoredItem(attr4.Get());
                }
                it.Next();
            }
        }
        InventoryFlagsGuard guard;
        ItemLocation::MoveAllItems(container, local88);
        inventory->backpack.NotifyObservers();
        target->inventory.NotifyObservers();
        target->SetObjectInteractive(1);

    }
}

