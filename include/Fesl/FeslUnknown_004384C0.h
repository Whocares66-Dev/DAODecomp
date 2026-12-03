#pragma once

#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/Collection.h"

namespace Fesl
{
// The award history subobject starts at +0x64 and installs the 0x00AE5664 table.
class FeslUnknown_004384C0 : public Collection<FeslUnknown_00437920>
{
  public:
    virtual ~FeslUnknown_004384C0() // inlined; scalar deleting 0x00438F80
    {
    }
    virtual unsigned Count() const;              // 0x0043FB10
    virtual FeslUnknown_00437920 *At(int index); // 0x00438D40
    virtual void Sort(Compare compare);          // 0x004383A0

    eastl::list<FeslUnknown_00437920> values;
};
} // namespace Fesl
