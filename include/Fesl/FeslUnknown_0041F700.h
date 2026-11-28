#pragma once
#include "Fesl/FeslUnknown_00421610.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class FeslUnknown_0041F700 : public FeslUnknown_00421610
{
  public:
    virtual void Initialize();
    virtual void Shutdown();
    virtual const char *Name(); // 0x0041F7A0
};

} // namespace Fesl
