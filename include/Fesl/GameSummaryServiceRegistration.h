#pragma once
#include "Fesl/RegisteredService.h"

namespace Fesl
{

// Service registration node, identified by its Name() string.
class GameSummaryServiceRegistration : public RegisteredService
{
  public:
    GameSummaryServiceRegistration()
    {
    }
    virtual void Initialize();  // 0x00429B20
    virtual void Shutdown();    // 0x0041F7B0
    virtual const char *Name(); // 0x0041F7E0
};

} // namespace Fesl
