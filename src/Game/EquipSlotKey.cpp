#include "EquipSlotKey.h"

// From src/Game/0x00652340_EquipSlotKey_EquipSlotKey.cpp
// FUNCTION: 0x00652340
EquipSlotKey::EquipSlotKey(int *pair)
{
    index = 0;
    group = 0;
    slot = pair[0];
    weaponSet = pair[1];
    unk10 = -1;
    unk14 = -1;
}
