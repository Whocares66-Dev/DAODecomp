#pragma once
// ItemTemplate: one function the address library files under this name, a
// static one (cdecl, no `this`). ReadDisplay 0x007532E0 opens an item template
// resource (a CExoGFF of resource type 0x7E9, allocated 0xD8 bytes, over the
// name in the first argument) and reads its display data: "Icon" (falling back
// to the base item's icon row of the rules, with the extension cut),
// "LocalizedName", "Description" and "AbilityID". Each output is written only
// when the template has it. Nothing in the exe creates an ItemTemplate or reads
// a member through one, so it declares no data and has no size.
#include "CResRef.h"
#include "ResRef.h"
#include "ECBase/ECString.h"

class ItemTemplate
{
  public:
    // Plain ret. Argument roles from the field names it reads and the order the
    // outputs are written.
    static void __cdecl ReadDisplay(const ResRef &resourceName, ECBase::ECString *name, ECBase::ECString *icon,
                                    ECBase::ECString *description,
                                    int *abilityId); // 0x007532E0
};
