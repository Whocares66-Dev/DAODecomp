#define STDWSTRING_GS_BUFFER
class Equipment;
// The shared location declaration does not yet expose this static overload.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); static ItemMove MoveItemTo(CCItem*, Equipment*, const ItemLocationKey&)
#include <ItemMove.h>
#undef MoveItemFindingPlace
#include <CRules.h>

namespace std {
template<> struct vector<void*> : ECBase::ECDynArray<void*> {
    bool empty() const;
};
}

struct ItemSlot {
    int type;
    int index;
    __forceinline ItemSlot(int slot, int weaponSet) : type(slot), index(weaponSet) {}
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

// Additional item operations and fields not yet exposed by the shared header.
class EquipItem : public CCItem {
public:
    int GetBaseItemType();
    __forceinline unsigned short GetBaseItemId() const { return baseItem; }
    char pad0[0x464 - 4];
    unsigned short baseItem;
    char pad1[0x5d0 - 0x466];
    Stub defaultAmmo;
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

class Equipment : public ItemLocation {
public:
    CCItem* GetItemAt(const ItemLocationKey& key);
};

class Inventory : public ItemLocation {
public:
    int vtable;
    int unk4;
    SmartData::Attribute<ItemLocation*> holder;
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
    TutorialControl* tutorial;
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
    SmartData::Attribute<unsigned int> id;
    char pad1[0x7c4 - 0x14];
    SmartData::Attribute<CCCreatureStats*> stats;
    char pad2[0xbe0 - 0x7d4];
    SmartData::Attribute<Equipment*> equipment;
    SmartData::Attribute<Inventory*> inventory;
    void DestroyMadeAmmo(int weaponSet);
    ItemMove Unequip(CCItem* item);
    unsigned char Equip(CCItem* item, int slot, int weaponSet);
};

// FUNCTION: 0x006BC7F0
unsigned char CCCreature::Equip(CCItem* item, int slot, int weaponSet)
{
    EquipItem* localItem = static_cast<EquipItem*>(item);
    InventoryFlagGuard guard(0x52);

    if (static_cast<EquipItem*>(item)->GetBaseItemType() == 7 && !static_cast<EquipItem*>(item)->defaultAmmo.GetByte_0xC())
    {
        DestroyMadeAmmo(weaponSet);
        ItemLocationKey primaryKey;
        *reinterpret_cast<ItemSlot*>(&primaryKey.tail) = ItemSlot(0, weaponSet);
        primaryKey.tail.field10 = -1;
        primaryKey.tail.field14 = -1;
        EquipItem* primary = static_cast<EquipItem*>(equipment.Get()->GetItemAt(primaryKey));
        ItemLocationKey secondaryKey;
        *reinterpret_cast<ItemSlot*>(&secondaryKey.tail) = ItemSlot(1, weaponSet);
        secondaryKey.tail.field10 = -1;
        secondaryKey.tail.field14 = -1;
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
        move.operator=(&ItemLocation::MoveItemFindingPlace(localItem, equipment.Get()));
        equipment.NotifyObservers();
    }
    else
    {
        ItemLocationKey destination;
        *reinterpret_cast<ItemSlot*>(&destination.tail) = ItemSlot(slot, weaponSet);
        destination.tail.field10 = -1;
        destination.tail.field14 = -1;
        move.operator=(&ItemLocation::MoveItemTo(localItem, equipment.Get(), destination));
    }

    if (move.success)
    {
        if (!reinterpret_cast<const std::vector<void*>&>(move.displaced).empty())
        {
            InventoryFlagGuard displacedFlags(0x10);
            SmartData::Attribute<ItemLocation*>& holder = inventory.Get()->holder;
            move.MoveItemsTo(holder.Get());
        }
        if (localItem->GetBaseItemType() == 3 ||
            localItem->GetBaseItemType() == 2 ||
            localItem->GetBaseItemType() == 5)
        {
            ItemLocationKey ammoKey;
            *reinterpret_cast<ItemSlot*>(&ammoKey.tail) = ItemSlot(2, weaponSet);
            ammoKey.tail.field10 = -1;
            ammoKey.tail.field14 = -1;
            EquipItem* ammo = static_cast<EquipItem*>(equipment.Get()->GetItemAt(ammoKey));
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
                        tutorial->SendEvent(0x42f, move.key.tail.slot);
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
