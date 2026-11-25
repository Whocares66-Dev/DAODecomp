#include "Equipment.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A2B40 CCCreature::GetHandItems. Check: python tools/daocheck.py <this file>

#include "SlotItemLocation.h"






// FUNCTION: 0x006A2B40
void CCCreature::GetHandItems(void** mainHand, void** offHand)
{
    Equipment* e = equipment.Get();
    *mainHand = (void*)e->slots.GetItemIdAt(0);
    e = equipment.Get();
    *offHand = (void*)e->slots.GetItemIdAt(1);
}
