#include "ItemLocationKey.h"
#include "ItemMove.h"
#include "ItemLocation.h"
#include "SlotItemLocation.h"
#include "EquipmentSet.h"
#include "Equipment.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
// Candidate for 0x00797660 Equipment::RemoveItem.

#include "DirtyFlaggable.h"  // verified class header (tools/adopt.py)








extern "C" void __cdecl _invalid_parameter_noinfo();



// FUNCTION: 0x00797660
void Equipment::RemoveItem(CCItem* item)
{
    void* it = item;
    ItemLocationKey key = FindItemLocationOrInvalid((CCItem *)(it));
    if (key.slot != 0xff) {
        unsigned int active = activeWeaponSet.Get();
        unsigned int idx = key.set;
        if (idx == active) {
            slots.Remove((CCItem *)(it), -1);
            return;
        }
        weaponSets[idx].Remove((CCItem *)(it), -1);
    }
}
