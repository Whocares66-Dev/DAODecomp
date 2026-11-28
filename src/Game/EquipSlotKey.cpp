#include "EquipSlotKey.h"

// From src/Game/0x00652340_EquipSlotKey_EquipSlotKey.cpp
// FUNCTION: 0x00652340
EquipSlotKey::EquipSlotKey(int *pair)
{
    unk0 = 0;
    unk4 = 0;
    unk8 = pair[0];
    unkC = pair[1];
    unk10 = -1;
    unk14 = -1;
}
