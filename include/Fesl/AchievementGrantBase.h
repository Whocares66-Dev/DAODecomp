#pragma once
#include "Fesl/AchievementService.h"

namespace Fesl
{
class FeslDateTime;
struct AchievementHistoryEntry;
template <class Element> class Collection;

// The 15-slot abstract interface at 0x00AE5564 is restored by 0x00438FB0.
// The concrete table at 0x00AE5684 supplies the signatures below.
class AchievementGrantBase
{
  public:
    virtual ~AchievementGrantBase() // 0x00436F10 (scalar deleting)
    {
    }
    virtual const char *GetName() const = 0;
    virtual const char *vf08() const = 0;
    virtual bool vf0C(char *key, char *out, unsigned size) = 0;
    virtual const AchievementService::Owner *vf10() const = 0;
    virtual bool vf14() = 0;
    virtual int vf18() = 0;
    virtual bool HasDate() = 0;
    virtual FeslDateTime *GetDate() = 0;
    virtual void vf24(AchievementService::DateRange *range) = 0;
    virtual Collection<AchievementHistoryEntry> *vf28() = 0; // the award's history
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
};
} // namespace Fesl
