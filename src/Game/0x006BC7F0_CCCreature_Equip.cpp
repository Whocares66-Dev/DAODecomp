namespace std {
template<class T> class vector {
public:
    char data[16];
    bool empty() const;
};
}
#include <CRules.h>

class CCItem;
class Equipment;
class ItemLocation;

struct ItemSlot {
    int type;
    int index;

    __forceinline ItemSlot(int slot, int weaponSet) : type(slot), index(weaponSet) {}
};

struct ItemLocationKey {
    int index;
    int group;
    ItemSlot slot;
    int unk10;
    int unk14;

    __forceinline ItemLocationKey(const ItemSlot& position)
        : index(0), group(0), slot(position), unk10(-1), unk14(-1) {}
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CCItem {
public:
    virtual ~CCItem();
    int GetBaseItemType();
    __forceinline unsigned short GetBaseItemId() const { return baseItem; }
    char pad0[0x464 - 4];
    unsigned short baseItem;   // 0x464
    char pad1[0x5d0 - 0x466];
    Stub defaultAmmo;          // 0x5d0
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void NotifyObservers();
    T Get();
    int pad[3];
};
}

class ItemMove {
public:
    unsigned char success;     // 0x00
    char pad0[0x0c - 1];
    int keySlot;               // 0x0c
    char pad1[0x1c - 0x10];
    CCItem* item;              // 0x1c
    std::vector<void*> displaced;  // 0x20
    char pad2[0x60 - 0x20 - 0x10];
    ItemMove();
    ItemMove(const ItemMove& other);
    ~ItemMove();
    ItemMove& operator=(const ItemMove& other);
    void MoveItemsTo(ItemLocation* holder);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    CCItem* GetItemAt(const ItemLocationKey& key);
    static ItemMove MoveItemFindingPlace(CCItem* item, Equipment* dest);
    static ItemMove MoveItemTo(CCItem* item, Equipment* dest, const ItemLocationKey& key);
};

class Equipment : public ItemLocation {
};

class Inventory : public ItemLocation {
public:
    int unk4;
    SmartData::Attribute<ItemLocation*> holder;   // +8
};

extern CRules* g_rules;
extern unsigned int g_inventoryFlags;
class InventoryFlagGuard {
public:
    unsigned int saved;
    __forceinline InventoryFlagGuard(unsigned int flags) : saved(g_inventoryFlags) {
        g_inventoryFlags = saved | flags;
    }
    __forceinline ~InventoryFlagGuard() { g_inventoryFlags = saved; }
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class TutorialControl {
public:
    void SendEvent(int type, int ev);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorial;  // 0x498
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCModule* GetModule();
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class CCCreatureStats {
public:
    void UpdateQuickbarUsable();
};

class CCObject {
public:
    void SetModelRoom();
};

class CCCreature : public CCObject {
public:
    int pad0;
    SmartData::Attribute<unsigned int> id;                 // 0x04
    char pad1[0x7c4 - 0x14];
    SmartData::Attribute<CCCreatureStats*> stats;          // 0x7c4
    char pad2[0xbe0 - 0x7d4];
    SmartData::Attribute<Equipment*> equipment;            // 0xbe0
    SmartData::Attribute<Inventory*> inventory;            // 0xbf0
    void DestroyMadeAmmo(int weaponSet);
    ItemMove Unequip(CCItem* item);
    unsigned char Equip(CCItem* item, int slot, int weaponSet);
};

// FUNCTION: 0x006BC7F0
unsigned char CCCreature::Equip(CCItem* item, int slot, int weaponSet)
{
    CCItem* localItem = item;
    InventoryFlagGuard guard(0x52);

    if (item->GetBaseItemType() == 7 && !item->defaultAmmo.GetByte_0xC())
    {
        DestroyMadeAmmo(weaponSet);
        ItemLocationKey primaryKey(ItemSlot(0, weaponSet));
        CCItem* primary = equipment.Get()->GetItemAt(primaryKey);
        ItemLocationKey secondaryKey(ItemSlot(1, weaponSet));
        CCItem* secondary = equipment.Get()->GetItemAt(secondaryKey);
        if (primary != 0)
        {
            unsigned short row = primary->baseItem;
            int ammoType = 0;
            g_rules->GetInt(6, row, 0xe6203b7e, &ammoType);
            if (ammoType == 0 || ammoType != localItem->GetBaseItemId())
            {
                Unequip(primary);
                if (secondary != 0)
                {
                    Unequip(secondary);
                }
            }
        }
    }

    ItemMove move;
    if (slot == 0xff)
    {
        move = ItemLocation::MoveItemFindingPlace(localItem, equipment.Get());
        equipment.NotifyObservers();
    }
    else
    {
        ItemLocationKey destination(ItemSlot(slot, weaponSet));
        move = ItemLocation::MoveItemTo(localItem, equipment.Get(), destination);
    }

    if (move.success)
    {
        if (!move.displaced.empty())
        {
            InventoryFlagGuard displacedFlags(0x10);
            SmartData::Attribute<ItemLocation*>& holder = inventory.Get()->holder;
            move.MoveItemsTo(holder.Get());
        }
        if (localItem->GetBaseItemType() == 3 ||
            localItem->GetBaseItemType() == 2 ||
            localItem->GetBaseItemType() == 5)
        {
            ItemLocationKey ammoKey(ItemSlot(2, weaponSet));
            CCItem* ammo = equipment.Get()->GetItemAt(ammoKey);
            if (ammo != 0 && !ammo->defaultAmmo.GetByte_0xC())
            {
                Unequip(ammo);
            }
        }
        if (g_clientExoApp->GetParty() != 0)
        {
            unsigned int myId = id.Get();
            if (g_clientExoApp->GetParty()->IsInParty(myId))
            {
                if (g_clientExoApp->GetModule() != 0)
                {
                    if (g_clientExoApp->GetModule()->tutorial != 0)
                    {
                        TutorialControl* tutorial = g_clientExoApp->GetModule()->tutorial;
                        tutorial->SendEvent(0x42f, move.keySlot);
                    }
                }
            }
        }
    }

    if (g_clientExoApp->GetGameMode() != 9)
    {
        SetModelRoom();
    }
    stats.Get()->UpdateQuickbarUsable();
    return move.success;
}
