#include <string.h>
#include "CCItem.h"
#include "DirtyFlaggable.h"

#include "SmartData/Attribute.h"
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

#include "Stub.h"

struct SlotIndex {
    unsigned value;
};
struct KeyPair {
    SlotIndex slot;
    unsigned set;
};

// the key as this function builds it, stores in the exe's order (ItemLocationKey's constructor stores in another)
struct FoundKey { int index, group; KeyPair position; int extra[2]; };
class Equipment {
public:
    int pad0[4];
    SmartData::Attribute<unsigned int> activeWeaponSet;  // +0x10
    CCCreature* owner;                                   // +0x20
    SlotItemLocation slots;                              // +0x24
    FoundKey FindLocationFor(CCItem* volatile item);
};

// FUNCTION: 0x00797EC0
FoundKey Equipment::FindLocationFor(CCItem* volatile item)
{
    FoundKey key;
    unsigned weaponSet;
    if (owner) {
        unsigned slot = 0;
        bool found = false;
        while (!found && slot < slots.count) {
            CCItem* equippedItem = slots.ItemIn(slot);
            if (equippedItem && equippedItem->irremovable.Get()) {
                if (slot == 0 && equippedItem->IsTwoHanded())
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
