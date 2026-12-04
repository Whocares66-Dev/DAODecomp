#pragma once

#include "ECBase/ECString.h"

class WeaponSetRecord
{
  public:
    WeaponSetRecord(int id, const ECBase::ECString &tree, const ECBase::ECString &overlay);
    int styleId;            // +0x0
    ECBase::ECString nameA; // +0x4
    ECBase::ECString nameB; // +0x20
};
