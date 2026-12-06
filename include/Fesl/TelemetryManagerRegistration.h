#pragma once
#include "Fesl/RegisteredService.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class TelemetryManagerRegistration : public RegisteredService
{
  public:
    TelemetryManagerRegistration()
    {
    }
    virtual void Initialize();
    virtual void Shutdown();    // 0x0041F890
    virtual const char *Name(); // 0x0041F8C0
};

} // namespace Fesl
