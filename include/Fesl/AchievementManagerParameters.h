#pragma once

namespace Fesl
{

// Abstract base of AchievementManagerParametersImpl, vftable 0x00AE1880. The
// destructor is the only concrete slot.
class AchievementManagerParameters
{
  public:
    // One offline award (0x44 bytes): Dump 0x0041ECD0 prints its group, id and Xbox 360 id. OnlineFeatures keeps
    // 400 of them at +0x140 and fills them through SetId and SetGroup.
    struct OfflineAwardId
    {
        void SetId(const char *source);    // 0x00437540: copies at most 32 bytes into id
        void SetGroup(const char *source); // 0x00437560: copies at most 32 bytes into group

        char id[32];     // +0x00
        char group[32];  // +0x20
        unsigned xboxId; // +0x40
    };

    AchievementManagerParameters()
    {
    }
    virtual void SetOfflineAwardIds(OfflineAwardId *ids, unsigned count) = 0;
    virtual const OfflineAwardId *GetOfflineAwardIds() const = 0;
    virtual unsigned GetOfflineAwardIdCount() const = 0;
    virtual ~AchievementManagerParameters()
    {
    } // 0x0041CBD0 (scalar deleting)
};

typedef char AchievementManagerParameters_OfflineAwardId_size
    [sizeof(AchievementManagerParameters::OfflineAwardId) == 0x44 ? 1 : -1];
typedef char FeslUnknown_0041CBD0_size[sizeof(AchievementManagerParameters) == 4 ? 1 : -1];

} // namespace Fesl
