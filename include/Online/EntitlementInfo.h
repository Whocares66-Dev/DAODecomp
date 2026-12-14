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
    EntitlementInfo(); // 0x00474190
    // Copy ctor (0x00475170) and destructor (0x004741E0) are compiler-generated
    // inline: the exe's _Destroy_range<PrereqItem *> 0x0047CC80 destroys the two
    // strings itself.
    ECBase::ECString microContentId; // +0x00 the offer's microContentID
                                     // (AddInItem::ParsePrereqItem 0x0049E290)
    int productId;                   // +0x1C the ProductID
    int titleStrref;                 // +0x20 the strref
    ECBase::ECString title;          // +0x24 the title
};
} // namespace Online
