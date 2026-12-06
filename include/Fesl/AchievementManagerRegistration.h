#pragma once
#include "Fesl/RegisteredService.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class AchievementManagerRegistration : public RegisteredService
{
  public:
    AchievementManagerRegistration()
    {
    }
    virtual void Initialize();
    virtual void Shutdown();    // 0x0041F830
    virtual const char *Name(); // 0x0041F880
};

} // namespace Fesl
