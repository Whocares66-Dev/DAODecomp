#pragma once
#include "Fesl/RegisteredService.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class RankingServiceRegistration : public RegisteredService
{
  public:
    RankingServiceRegistration()
    {
    }
    virtual void Initialize();  // 0x00429B40
    virtual void Shutdown();    // 0x0041F7F0
    virtual const char *Name(); // 0x0041F820
};

} // namespace Fesl
