#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59C0.
class FeslUnknown_00442930 : public FeslUnknown_00422490
{
  public:
    virtual __forceinline void *GetValue()
    {
        return value;
    }
    virtual __forceinline void SetValue(const void *input)
    {
        value = const_cast<void *>(input);
    }
    virtual void ReleaseValue(); // 0x00442930

  private:
    void *value;
};

typedef char FeslUnknown_00442930_size[sizeof(FeslUnknown_00442930) == 0xC ? 1 : -1];

} // namespace Fesl
