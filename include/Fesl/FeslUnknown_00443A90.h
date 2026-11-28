#pragma once

#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl
{

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59B0.
class FeslUnknown_00443A90 : public FeslUnknown_00422490
{
  public:
    virtual __forceinline void *GetValue()
    {
        return storage;
    }
    virtual void SetValue(const void *input); // 0x00443C30
    virtual void ReleaseValue();              // 0x00443A90

  private:
    unsigned storage[64];
};

typedef char FeslUnknown_00443A90_size[sizeof(FeslUnknown_00443A90) == 0x108 ? 1 : -1];

} // namespace Fesl
