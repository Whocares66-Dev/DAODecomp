#pragma once
#include "ECBase/ECString.h"
#include "Online/EntitlementInfo.h"

// An add-in's prerequisite: an entitlement with no members of its own (the
// PrereqItem array's resize builds its fill value with
// Online::EntitlementInfo's constructor 0x00474190,
// ECDynArray<PrereqItem>::ECDynArray(unsigned) 0x00485550).
struct PrereqItem : Online::EntitlementInfo
{
};

// An add-in's PRC entry, 0x20 bytes (the PRCItem array steps by 0x20): the
// microContentID and the ProductID (AddInItem::ParsePRCItem 0x0049E130).
struct PRCItem
{
    ECBase::ECString name; // +0x00
    int id;                // +0x1C
};
