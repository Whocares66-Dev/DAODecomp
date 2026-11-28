#pragma once
#include "Fesl/FeslUnknown_00421610.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class FeslUnknown_0041F7F0 : public FeslUnknown_00421610
{
  public:
    virtual void Initialize();  // 0x00429B40
    virtual void Shutdown();    // 0x0041F7F0
    virtual const char *Name(); // 0x0041F820
};

} // namespace Fesl
