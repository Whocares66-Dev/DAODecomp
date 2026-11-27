#pragma once

#include "ECBase/ECString.h"

class WeaponSetRecord {
public:
  WeaponSetRecord(int id, const ECBase::ECString &tree,
                  const ECBase::ECString &overlay);
  int styleId;            // +0x0 own, 1 files
  ECBase::ECString nameA; // +0x4 own, 1 files
  ECBase::ECString nameB; // +0x20 own, 1 files
};
