#include "PCH/GamePCH.h"
#include "EquipmentSet.h"
#include <map>
#include "ItemLocation.h"
#include "SlotItemLocation.h"

// FUNCTION: 0x0080D390
EquipmentSet::EquipmentSet() : SlotItemLocation(0xffffffff, 0xff)
{
    AddSlot(0);
    AddSlot(1);
    AddSlot(2);
}

// FUNCTION: 0x0080D400
EquipmentSet::~EquipmentSet()
{
}
