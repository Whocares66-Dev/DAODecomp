#include "Equipment.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A0ED0 CCCreature::ForEachHandSlotItem.

#include "SlotItemLocation.h"






// FUNCTION: 0x006A0ED0
void CCCreature::ForEachHandSlotItem(void* callback)
{
    static const unsigned int s_handSlots[3] = { 0, 1, 2 };
    for (unsigned int i = 0; i < 3; ++i)
    {
        unsigned int slot = s_handSlots[i];
        Equipment* eq = equipment.Get();
        void* item = eq->slots.ItemIn(slot);
        if (item != 0)
        {
            ((void (__cdecl*)(void*))callback)(item);
        }
    }
}
