#pragma once

#include "ECBase/ECString.h"

class CombatTreeSetRecord
{
  public:
    CombatTreeSetRecord();
    int weaponSet;         // +0x0 own, 1 files; also: int styleId (used, 1 files)
    ECBase::ECString name; // +0x4 own, 1 files; also: std::wstring nameA (used, 1
                           // files); overlapped by weaker: int unk1C +0x1C
    ECBase::ECString desc; // +0x20 own, 1 files; also: std::wstring nameB (used, 1 files)
};
