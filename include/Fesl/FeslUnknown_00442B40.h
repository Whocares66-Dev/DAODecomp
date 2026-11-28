#pragma once

#include <Fesl/FeslUnknown_004425C0.h>

namespace Fesl
{

// The second list in 0x004430B0 substitutes the 0x24-byte node variant.
class FeslUnknown_00442B40 : public FeslUnknown_004425C0
{
  public:
    FeslUnknown_00442B40();

    // The implicit destructor supplies the scalar deleting destructor at
    // 0x00442BF0.
    FeslUnknown_00422490 *FUN_00442B40(unsigned count); // 0x00442B40
    void *FUN_00442CE0(int index, const void *value);   // 0x00442CE0
};

typedef char FeslUnknown_00442B40_size[sizeof(FeslUnknown_00442B40) == 0x2c ? 1 : -1];

} // namespace Fesl
