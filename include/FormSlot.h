#pragma once
// sizeof 0x40: one shape-form rim slot of FormPackage::s_slots (nine of them, 0x00C063E8).
#include <stddef.h>
#include "ECBase/ECString.h"

class FormSlot
{
  public:
    int abilityId;                 // +0x0
    ECBase::ECString rimName;      // +0x4 the slot's rim file
    ECBase::ECString templateName; // +0x20 the creature template that summons it (empty for the forms)
    bool loaded;                   // +0x3C
};

namespace FormPackage
{
extern FormSlot s_slots[9]; // 0x00C063E8
}
