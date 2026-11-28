#pragma once

namespace Fesl
{

// Abstract base of AchievementManagerParameters, vftable 0x00AE1880. The
// destructor is the only concrete slot.
class FeslUnknown_0041CBD0
{
  public:
    struct OfflineAwardId
    {
        char id[32];
        char group[32];
        unsigned xboxId;
    };

    virtual void SetOfflineAwardIds(OfflineAwardId *ids, unsigned count) = 0;
    virtual const OfflineAwardId *GetOfflineAwardIds() const = 0;
    virtual unsigned GetOfflineAwardIdCount() const = 0;
    virtual ~FeslUnknown_0041CBD0(); // 0x0041CBD0 (scalar deleting)
};

typedef char FeslUnknown_0041CBD0_size[sizeof(FeslUnknown_0041CBD0) == 4 ? 1 : -1];

} // namespace Fesl
