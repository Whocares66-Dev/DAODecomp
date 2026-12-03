#pragma once

#include "Fesl/AchievementManagerParameters.h"

namespace Fesl
{

// TitleParametersImpl+0x1EC, size 0xC, vftable 0x00AE3400. The dump labels the
// 0x44-byte records as offline award IDs.
class AchievementManagerParametersImpl : public AchievementManagerParameters
{
  public:
    virtual void SetOfflineAwardIds(OfflineAwardId *ids,
                                    unsigned count);          // 0x0041ECB0
    virtual const OfflineAwardId *GetOfflineAwardIds() const; // 0x00A222A0
    virtual unsigned GetOfflineAwardIdCount() const;          // 0x007B51E0
    virtual ~AchievementManagerParametersImpl();                  // 0x0041CBD0

    void Dump() const; // 0x0041ECD0

    OfflineAwardId *offlineAwardIds;
    unsigned offlineAwardIdCount;
};

typedef char AchievementManagerParameters_size[sizeof(AchievementManagerParametersImpl) == 0xc ? 1 : -1];

} // namespace Fesl
