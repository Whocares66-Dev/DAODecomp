#pragma once
#include "Fesl/FeslUnknown_00421610.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class FeslUnknown_0041F890 : public FeslUnknown_00421610
{
  public:
    virtual void Initialize();
    virtual void Shutdown();    // 0x0041F890
    virtual const char *Name(); // 0x0041F8C0
};

} // namespace Fesl
