#pragma once
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/FeslUnknown_004371B0.h"
namespace Fesl
{
// Table 0x00AE5720 extends the collection interface with a name/owner lookup.
class FeslUnknown_00438300 : public FeslUnknown_00438280<FeslUnknown_004371B0>
{
  public:
    virtual ~FeslUnknown_00438300();                                       // 0x0043C0D0 (scalar deleting)
    virtual unsigned Count() const;                                        // 0x0043FB10
    virtual FeslUnknown_004371B0 *Find(const char *name);                  // 0x00438280
    virtual FeslUnknown_004371B0 *At(int index);                           // 0x00438D40
    virtual void Sort(Compare compare);                                    // 0x0043AF10
    virtual FeslUnknown_004371B0 *FindOwned(const char *name, __int64 id); // 0x00438300
    eastl::list<FeslUnknown_004371B0> values;
};
} // namespace Fesl
