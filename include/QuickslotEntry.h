#pragma once

#include <windows.h>
#include "ECBase/ECString.h"
#include "CResRef.h"

class QuickslotEntry
{
  public:
    QuickslotEntry();
    int abilityId;         // +0x0
    ECBase::ECString name; // +0x4
    CResRef resRef;        // +0x20
    int errorReason;       // +0x64
    bool flag68;           // +0x68
};
