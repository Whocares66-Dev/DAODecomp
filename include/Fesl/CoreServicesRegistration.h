#pragma once
#include "Fesl/RegisteredService.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class CoreServicesRegistration : public RegisteredService
{
  public:
    CoreServicesRegistration()
    {
    }
    virtual void Initialize();  // 0x00430320
    virtual void Shutdown();    // 0x0041F700
    virtual const char *Name(); // 0x0041F7A0
};

} // namespace Fesl
