#pragma once

#include "ECBase/ECString.h"

class CombatTreeSetRecord
{
  public:
    CombatTreeSetRecord();  // 0x006A4450
    ~CombatTreeSetRecord(); // 0x00A322A0 (folded with NameRegistry::Entry40::~Entry40)
    int weaponSet;          // +0x0 own, 1 files; also: int styleId (used, 1 files)
    ECBase::ECString name;  // +0x4 own, 1 files; also: std::wstring nameA (used, 1
                            // files); overlapped by weaker: int unk1C +0x1C
    ECBase::ECString desc;  // +0x20 own, 1 files; also: std::wstring nameB (used, 1 files)
};

// The linker shared the two-string cleanup with NameRegistry::Entry40.
inline __declspec(noinline) CombatTreeSetRecord::~CombatTreeSetRecord()
{
}
