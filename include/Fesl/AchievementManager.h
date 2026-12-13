#pragma once
#include "Fesl/AchievementService.h"

#include "Fesl/FeslUnknown_0041CC30.h"

namespace Fesl
{
class AchievementManagerListener;
class AchievementGroup;
class AchievementGroupList;
class AchievementGrant;
class AchievementGrantList;
class AchievementAward;
class AchievementAwardList;

// Intermediate primary interface at 0x00AE55F0. Its 25 pure slots follow
// the deleting destructor. The primary concrete table starts at 0x00AE57B0.
// Depth-1 inlining keeps ~AchievementManager inline while leaving ~ManagerBase (0x0041E4A0) out of line
// in AchievementManager's deleting destructor (0x00437600) and AchievementManagerImpl::~AchievementManagerImpl
// (0x00440450).
#pragma inline_depth(1)
class AchievementManager : public ManagerBase
{
  public:
    virtual ~AchievementManager() // scalar deleting 0x00437600
    {
    }
    virtual void AddListener(AchievementManagerListener *) = 0;
    virtual void RemoveListener(AchievementManagerListener *) = 0;
    virtual int GetStatus() const = 0;
    virtual void PrimarySlot10() = 0;
    // The profile reader splits the buffer in place. The writer puts a version and checksum in the first
    // 0x80 bytes and appends text records after them. Slot 0x1C counts only records marked for saving.
    virtual int ReadLocalAchievementData(char *buffer, int size) = 0;
    virtual void WriteLocalAchievementData(unsigned char *buffer, unsigned size) = 0;
    virtual int GetLocalAchievementDataSize() const = 0;
    virtual int GetOfflineAwardBufferSize() const = 0;
    virtual AchievementGroupList *PrimarySlot24() = 0;
    virtual AchievementGroup *PrimarySlot28(const char *name) = 0;
    virtual AchievementGrant *FindGrantByName(const char *name) = 0;
    virtual AchievementAwardList *GetAwards() = 0;
    virtual AchievementAward *FindAwardByName(const char *name) = 0;
    virtual void RequestOwnedGrantsByGroup(const AchievementService::Owner *owners, unsigned count, const char **names,
                                           unsigned nameCount) = 0;
    virtual void RequestOwnedGrants(const AchievementService::Owner *owners, unsigned count, const char **names,
                                    unsigned nameCount) = 0;
    virtual AchievementGrantList *GetOwnedGrants() = 0;
    virtual void ClearOwnedGrants() = 0;
    virtual void RequestOwnedAwardsByGroup(const AchievementService::Owner *owners, unsigned count, const char **names,
                                           unsigned nameCount) = 0;
    virtual AchievementAwardList *GetOwnedAwards() = 0;
    virtual void ClearOwnedAwards() = 0;
    virtual void PrimarySlot54(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void UnsetAchievements(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void EvalAchievements(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void EvalAchievementsByGroup(const AchievementService::Owner *owner, const char **names,
                                         unsigned count) = 0;
    virtual void PrimarySlot64(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
};
#pragma inline_depth()
} // namespace Fesl
