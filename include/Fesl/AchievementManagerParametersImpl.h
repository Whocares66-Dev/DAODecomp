#pragma once

#include "Fesl/AchievementManagerParameters.h"

namespace Fesl
{

// TitleParametersImpl+0x1EC, size 0xC, vftable 0x00AE3400. The dump labels the
// 0x44-byte records as offline award IDs.
class AchievementManagerParametersImpl : public AchievementManagerParameters
{
  public:
    AchievementManagerParametersImpl()
    {
    }
    virtual void SetOfflineAwardIds(OfflineAwardId *ids,
                                    unsigned count);         // 0x0041ECB0
    virtual const OfflineAwardId *GetOfflineAwardIds() const // 0x00A222A0
    {
        return offlineAwardIds;
    }
    virtual unsigned GetOfflineAwardIdCount() const // 0x007B51E0
    {
        return offlineAwardIdCount;
    }

    void Dump() const; // 0x0041ECD0

    OfflineAwardId *offlineAwardIds;
    unsigned offlineAwardIdCount;
};

typedef char AchievementManagerParameters_size[sizeof(AchievementManagerParametersImpl) == 0xc ? 1 : -1];

} // namespace Fesl
