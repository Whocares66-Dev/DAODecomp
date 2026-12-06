#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59C0.
class PointerPoolNode : public PoolNode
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
    virtual void ReleaseValue() // 0x00442930
    {
        value = 0;
    }

  private:
    void *value;
};

typedef char FeslUnknown_00442930_size[sizeof(PointerPoolNode) == 0xC ? 1 : -1];

} // namespace Fesl
