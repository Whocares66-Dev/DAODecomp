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
    virtual int PrimarySlot14(char *buffer, int size) = 0;
    virtual void PrimarySlot18(char *buffer, unsigned size) = 0;
    virtual int PrimarySlot1C() const = 0;
    virtual int PrimarySlot20() const = 0;
    virtual AchievementGroupList *PrimarySlot24() = 0;
    virtual AchievementGroup *PrimarySlot28(const char *name) = 0;
    virtual AchievementGrant *PrimarySlot2C(const char *name) = 0;
    virtual AchievementAwardList *PrimarySlot30() = 0;
    virtual AchievementAward *PrimarySlot34(const char *name) = 0;
    virtual void PrimarySlot38(const AchievementService::Owner *owners, unsigned count, const char **names,
                               unsigned nameCount) = 0;
    virtual void PrimarySlot3C(const AchievementService::Owner *owners, unsigned count, const char **names,
                               unsigned nameCount) = 0;
    virtual AchievementGrantList *PrimarySlot40() = 0;
    virtual void PrimarySlot44() = 0;
    virtual void PrimarySlot48(const AchievementService::Owner *owners, unsigned count, const char **names,
                               unsigned nameCount) = 0;
    virtual AchievementAwardList *PrimarySlot4C() = 0;
    virtual void PrimarySlot50() = 0;
    virtual void PrimarySlot54(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void PrimarySlot58(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void PrimarySlot5C(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void PrimarySlot60(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
    virtual void PrimarySlot64(const AchievementService::Owner *owner, const char **names, unsigned count) = 0;
};
#pragma inline_depth()
} // namespace Fesl
