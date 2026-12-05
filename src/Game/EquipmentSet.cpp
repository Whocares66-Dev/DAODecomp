#include "PCH/GamePCH.h"
#include "EquipmentSet.h"
#include <map>
#include "ItemLocation.h"
#include "SlotItemLocation.h"

// From src/Game/0x0080D390_EquipmentSet_EquipmentSet.cpp
// FUNCTION: 0x0080D390
EquipmentSet::EquipmentSet() : SlotItemLocation((void *)-1, 0xff)
{
    AddSlot(0);
    AddSlot(1);
    AddSlot(2);
}

// From src/Game/0x0080D400_EquipmentSet_EquipmentSet.cpp
// FUNCTION: 0x0080D400
EquipmentSet::~EquipmentSet()
{
}
