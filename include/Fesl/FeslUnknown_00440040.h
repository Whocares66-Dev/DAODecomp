#pragma once
#include "Fesl/Collection.h"
#include "Fesl/FeslUnknown_00437050.h"

namespace Fesl
{
// 0x00440070 constructs the list at manager +0x60, with table 0x00AE5760.
class FeslUnknown_00440040 : public NamedCollection<FeslUnknown_00437050>
{
  public:
    virtual ~FeslUnknown_00440040() // scalar deleting 0x00440040
    {
    }
    virtual unsigned Count() const;                       // 0x0043FB10
    virtual FeslUnknown_00437050 *Find(const char *name); // 0x00438280
    virtual FeslUnknown_00437050 *At(int index);          // 0x00438D40
    virtual void Sort(Compare compare);                   // 0x0043FAD0

    eastl::list<FeslUnknown_00437050> values;
};
typedef char GroupListSize[sizeof(FeslUnknown_00440040) == 0x10 ? 1 : -1];
} // namespace Fesl
