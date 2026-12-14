#include "PCH/GamePCH.h"
#include "EquipmentSet.h"
#include <map>
#include "ItemLocation.h"
#include "SlotItemLocation.h"
#include "Game/ScriptConstants.h"

// FUNCTION: 0x0080D390
EquipmentSet::EquipmentSet() : SlotItemLocation(0xffffffff, ScriptConst::INVENTORY_SLOT_INVALID)
{
    AddSlot(ScriptConst::INVENTORY_SLOT_MAIN);
    AddSlot(ScriptConst::INVENTORY_SLOT_OFFHAND);
    AddSlot(ScriptConst::INVENTORY_SLOT_RANGEDAMMO);
}

// FUNCTION: 0x0080D400
EquipmentSet::~EquipmentSet()
{
}
