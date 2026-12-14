#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59C0.
class PointerPoolNode : public PoolNode
{
  public:
    virtual void *GetValue()
    {
        return value;
    }
    virtual void SetValue(const void *input)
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

} // namespace Fesl
