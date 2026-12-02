#pragma once
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/FeslUnknown_00436F30.h"
namespace Fesl
{
// Named group of awards with the collection table at 0x00AE570C.
class FeslUnknown_0043AED0 : public FeslUnknown_00438280<FeslUnknown_00436F30>
{
  public:
    virtual ~FeslUnknown_0043AED0();                      // scalar deleting at 0x0043C0A0
    virtual unsigned Count() const;                       // 0x0043FB10
    virtual FeslUnknown_00436F30 *Find(const char *name); // 0x00438280
    virtual FeslUnknown_00436F30 *At(int index);          // 0x00438D40
    virtual void Sort(Compare compare);                   // 0x0043AED0
    eastl::list<FeslUnknown_00436F30> values;
};
} // namespace Fesl
