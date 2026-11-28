#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59D0.
class FeslUnknown_00442940 : public FeslUnknown_00422490
{
  public:
    virtual __forceinline void *GetValue()
    {
        return value;
    }
    virtual void SetValue(const void *input); // 0x00442DA0
    virtual void ReleaseValue();              // 0x00442940

  private:
    unsigned value[7];
};

typedef char FeslUnknown_00442940_size[sizeof(FeslUnknown_00442940) == 0x24 ? 1 : -1];

} // namespace Fesl
