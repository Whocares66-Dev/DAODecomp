#include "../../include/Equipment.h"
#include "../../include/ItemMove.h"

// FUNCTION: 0x00797AA0
void Equipment::AddAt(CCItem* item, const ItemLocationKey& location)
{
    unsigned int set = location.set;
    if (set >= (unsigned int)GetSetCount())
        set = activeWeaponSet.Get();
    unsigned int active = activeWeaponSet.Get();
    const ItemLocationKey& loc = location;
    if (set == active) {
        ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(loc.slot, set));
        slots.Add(item, key);
    } else {
        ItemLocationKey key(0u, 0u, ItemLocationKeySlotSet(loc.slot, set));
        weaponSets[set].Add(item, key);
    }
}
