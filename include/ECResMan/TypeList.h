#pragma once
// ECResMan::TypeList: the list of resource type names, a dynamic array of
// strings (AddUnique 0x004D0060 has `this` as the array: first at +4, last at
// +8; it calls ECDynArray<string>::IndexOf 0x0051F550, whose element stride is
// 0x1C, an ECString; its grow path 0x004CF5E0 divides by 0x1C). Nothing proves
// members beyond the array, so it adds none; no size assert (no allocation, no
// neighbouring member). No virtual functions.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

namespace ECResMan
{
class TypeList : public ECBase::ECDynArray<ECBase::ECString>
{
  public:
    unsigned int AddUnique(ECBase::ECString *type); // 0x004D0060, ret 4: the index of *type,
                                                    // appending it first when absent
};
} // namespace ECResMan
