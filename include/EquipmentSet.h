#pragma once
// EquipmentSet: one weapon set of an Equipment (the elements of Equipment::weaponSets are 0x20 bytes, Equipment::SwitchToSet
// 0x0079785D shl eax,5). It adds no member to SlotItemLocation (structs.csv EquipmentSet sizeof 0x20); its constructor
// 0x0080D390 calls SlotItemLocation::SlotItemLocation 0x007F5290.
#include "SlotItemLocation.h"

class EquipmentSet : public SlotItemLocation {
public:
    EquipmentSet();                // 0x0080D390
    virtual ~EquipmentSet();       // slot 0, 0x00798530 (body 0x0080D400)
};

typedef char EquipmentSet_size_0x20[sizeof(EquipmentSet) == 0x20 ? 1 : -1];
