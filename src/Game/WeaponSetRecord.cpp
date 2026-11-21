#include "../../include/WeaponSetRecord.h"

// From src/Game/0x007C3410_WeaponSetRecord_WeaponSetRecord.cpp
// FUNCTION: 0x007C3410
WeaponSetRecord::WeaponSetRecord(int id, const std::wstring& tree, const std::wstring& overlay)
{
    styleId = id;
    nameA = tree;
    nameB = overlay;
}
