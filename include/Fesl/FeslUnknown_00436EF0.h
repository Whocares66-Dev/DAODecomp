#pragma once

namespace Fesl
{
// Table 0x00AE56FC; 0x00439420 supplies 50 24-byte tree nodes.
// The third slot is a zero-argument count getter. The tag selector with
// the folded base vftable at 0x00AE5558 has a different signature here.
template <class T> class FeslUnknown_00436EF0
{
  public:
    virtual ~FeslUnknown_00436EF0()
    {
    }
    virtual int GetError(T *key) = 0;
    virtual unsigned Count() const = 0;
};
} // namespace Fesl
