#pragma once
#include <Fesl/AchievementService.h>

namespace Fesl
{

// Default initialization for a 32-byte text field and its two counters.
class FeslUnknown_0041CCB0 : public AchievementService::Source
{
  public:
    __forceinline char *GetText()
    {
        return type;
    }

    FeslUnknown_0041CCB0(); // 0x0041CCB0
};

} // namespace Fesl
