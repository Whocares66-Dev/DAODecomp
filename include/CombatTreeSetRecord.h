#pragma once

#include "ECBase/ECString.h"

class CombatTreeSetRecord
{
  public:
    CombatTreeSetRecord();  // 0x006A4450
    CombatTreeSetRecord(int id, const ECBase::ECString &tree, const ECBase::ECString &overlay); // 0x007C3410
    CombatTreeSetRecord &operator=(const CombatTreeSetRecord &source);                         // 0x0069F7E0
    ~CombatTreeSetRecord(); // 0x00A322A0 (folded with NameRegistry::Entry40::~Entry40)
    int weaponSet;          // +0x0
    ECBase::ECString name;  // +0x4
    ECBase::ECString desc;  // +0x20
};

// The linker shared the two-string cleanup with NameRegistry::Entry40.
inline __declspec(noinline) CombatTreeSetRecord::~CombatTreeSetRecord()
{
}
