#pragma once

#include "Fesl/FeslUnknown_00437920.h"
#include <EASTL/list.h>

namespace Fesl
{
// The award history subobject starts at +0x64 and installs the 0x00AE5664 table.
class FeslUnknown_004384C0
{
  public:
    virtual ~FeslUnknown_004384C0();       // 0x00438F80 (scalar deleting)
    virtual unsigned Count() const;        // 0x0043FB10
    virtual FeslUnknown_00437920 *At(int); // 0x00438D40
    virtual void Sort(int(__cdecl *)(const FeslUnknown_00437920 *, const FeslUnknown_00437920 *)); // 0x004383A0
    eastl::list<FeslUnknown_00437920> history;
};
} // namespace Fesl
