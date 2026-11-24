#include <ItemMove.h>
#include <CCItem.h>
class Equipment;
#include <CRules.h>

// The exe calls the displaced list's empty out of line (0x0086BEE0).
namespace std {
template<> bool vector<void*>::empty() const;
}

struct ItemSlot {
    int type;
    int index;
    __forceinline ItemSlot(int slot, int weaponSet) : type(slot), index(weaponSet) {}
};

#include "Stub.h"

class Equipment : public ItemLocation {
public:
};

class Inventory : public ItemLocation {
public:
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

class CCCreature {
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
    CCItem* localItem = item;
    InventoryFlagGuard guard(0x52);

    if (item->GetBaseItemType() == 7 && !item->defaultAmmo.Get())
    {
        DestroyMadeAmmo(weaponSet);
        ItemLocationKey primaryKey;
        *reinterpret_cast<ItemSlot*>(&primaryKey.slot) = ItemSlot(0, weaponSet);
        primaryKey.field10 = -1;
        primaryKey.field14 = -1;
        CCItem* primary = equipment.Get()->GetItemAt(primaryKey);
        ItemLocationKey secondaryKey;
        *reinterpret_cast<ItemSlot*>(&secondaryKey.slot) = ItemSlot(1, weaponSet);
        secondaryKey.field10 = -1;
        secondaryKey.field14 = -1;
        CCItem* secondary = equipment.Get()->GetItemAt(secondaryKey);
        if (primary != 0)
        {
            unsigned short row = primary->baseItemRow;
            int ammoType = 0;
            g_rules->GetInt(6, row, 0xe6203b7e, &ammoType);
            if (ammoType == 0 || ammoType != localItem->GetBaseItem())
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
        ItemLocationKey destination;
        *reinterpret_cast<ItemSlot*>(&destination.slot) = ItemSlot(slot, weaponSet);
        destination.field10 = -1;
        destination.field14 = -1;
        move = ItemLocation::MoveItemTo(localItem, equipment.Get(), &destination);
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
            *reinterpret_cast<ItemSlot*>(&ammoKey.slot) = ItemSlot(2, weaponSet);
            ammoKey.field10 = -1;
            ammoKey.field14 = -1;
            CCItem* ammo = equipment.Get()->GetItemAt(ammoKey);
            if (ammo != 0 && !ammo->defaultAmmo.Get())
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
                        tutorial->SendEvent(0x42f, move.key.slot);
                    }
                }
            }
        }
    }

    if (g_clientExoApp->GetGameMode() != 9)
    {
        ((CCObject*)this)->SetModelRoom();
    }
    stats.Get()->UpdateQuickbarUsable();
    return move.success;
}
