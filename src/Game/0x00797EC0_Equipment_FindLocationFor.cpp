#include <string.h>
#include "CItem.h"
#include "DirtyFlaggable.h"

namespace SmartData {
template<class T>
class Attribute {
public:
    int pad0[4];
    T Get();
};
}

class CCItem;
class CCCreature {
public:
    bool CanEquipItemInSlot(CCItem* item, int slot, unsigned char* reason);
};

class SlotItemLocation {
public:
    int pad0[4];
    unsigned count;
    int pad1[3];
    CCItem* ItemIn(int slot);
};

class Stub {
public:
    bool GetByte_0xC();
};

class CCItem {
public:
    int pad0[0x440 / 4];
    CItem item;
    int pad4A8[(0x630 - 0x4A8) / 4];
    Stub unk630;
};

struct SlotIndex {
    unsigned value;
};
struct KeyPair {
    SlotIndex slot;
    unsigned set;
};

struct ItemLocationKey { int index, group; KeyPair position; int extra[2]; };
class Equipment {
public:
    int pad0[4];
    SmartData::Attribute<unsigned int> activeWeaponSet;  // +0x10
    CCCreature* owner;                                   // +0x20
    SlotItemLocation slots;                              // +0x24
    ItemLocationKey FindLocationFor(CCItem* volatile item);
};

// FUNCTION: 0x00797EC0
ItemLocationKey Equipment::FindLocationFor(CCItem* volatile item)
{
    ItemLocationKey key;
    unsigned weaponSet;
    if (owner) {
        unsigned slot = 0;
        bool found = false;
        while (!found && slot < slots.count) {
            CCItem* equippedItem = slots.ItemIn(slot);
            if (equippedItem && equippedItem->unk630.GetByte_0xC()) {
                if (slot == 0 && equippedItem->item.IsTwoHanded())
                    ++slot;
            } else if (owner->CanEquipItemInSlot(item, slot, 0)) {
                found = true;
                continue;
            }
            ++slot;
        }
        if (found) {
            weaponSet = activeWeaponSet.Get();
            key.position.slot.value = slot;
            goto done;
        }
    }
    // VC8 coalesces these initializations into one register store.
    {
        unsigned* field = &key.position.slot.value;
        for (int i = 0; i < 2; ++i)
            *field = 0xff;
        key.position.slot.value = 0xff;
    }
    weaponSet = -1;
done:
    key.position.set = weaponSet;
    key.index = 0;
    key.group = 0;
    int defaults[2];
    memset(defaults, -1, sizeof(defaults));
    for (int i = 1; i >= 0; --i)
        key.extra[i] = defaults[i];
    return key;
}
