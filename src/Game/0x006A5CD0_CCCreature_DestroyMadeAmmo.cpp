// Candidate for 0x006A5CD0 CCCreature::DestroyMadeAmmo.

#include "CGameObject.h"  // verified class header (tools/adopt.py)
struct SlotKey;
// Complete the ItemLocation method declarations for this translation unit.
#define MoveItemFindingPlace(...) MoveItemFindingPlace(__VA_ARGS__); \
    CCItem* GetItemAt(SlotKey* key); \
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count)
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#undef MoveItemFindingPlace
extern int g_inventoryFlags;

struct ItemSlot {
    int type, index;
    __forceinline ItemSlot(int t, int i) { type = t; index = i; }
};

struct SlotKey {
    int a, b;
    ItemSlot slot;
    int c, d;
    __forceinline SlotKey(const ItemSlot& s) : slot(s) { a = 0; b = 0; c = -1; d = -1; }
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CCCreature {
public:
    char pad0[0xBE0];
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipment;  // 0xBE0
    void DestroyMadeAmmo(int weaponSet);
};

#pragma strict_gs_check(on)
// FUNCTION: 0x006A5CD0
void CCCreature::DestroyMadeAmmo(int weaponSet)
{
    if (g_inventoryFlags & 0x200)
        return;
    SlotKey key(ItemSlot(2, weaponSet));
    CCItem* item = reinterpret_cast<ItemLocation*>(equipment.Get())->GetItemAt(&key);
    if (item != 0 && reinterpret_cast<Stub*>(reinterpret_cast<char*>(item) + 0x5d0)->GetByte_0xC() != 0)
    {
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, 1);
        if (move.success == 1)
        {
            move.item->ForScript_DestroyObject(0);
        }
    }
}
