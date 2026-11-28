#pragma once
#include "ECBase/ECString.h"

namespace Online
{
// 0x40 bytes (the PrereqItem array steps by 0x40). The constructor 0x00474190
// builds the two strings with the pool string's default constructor 0x004C0D90
// (at +0 and +0x24) and leaves the two ints alone.
class EntitlementInfo
{
  public:
    EntitlementInfo();                             // 0x00474190
    EntitlementInfo(const EntitlementInfo &other); // 0x00475170
    ~EntitlementInfo();                            // 0x004741E0
    ECBase::ECString w00;                          // +0x00 the offer's microContentID
                                                   // (AddInItem::ParsePrereqItem 0x0049E290)
    int unk1c;                                     // +0x1C the ProductID
    int unk20;                                     // +0x20
    ECBase::ECString w24;                          // +0x24 the title
};
} // namespace Online
