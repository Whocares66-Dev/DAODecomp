#pragma once

#include <windows.h>
#include "ECBase/ECString.h"
#include "CResRef.h"
#include "ResRef.h"

class QuickslotEntry
{
  public:
    QuickslotEntry();
    unsigned int abilityId;  // +0x0
    ECBase::ECString name;   // +0x4
    ResRef resRef;           // +0x20
    int errorReason;         // +0x64
    bool errorReasonChanged; // +0x68
};
