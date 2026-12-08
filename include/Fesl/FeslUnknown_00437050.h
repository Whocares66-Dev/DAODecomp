#pragma once
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include <stddef.h>

namespace Fesl
{
class TxnPacket;

// The award group's eight-slot abstract table 0x00AE1BA4 (folded empty destructor 0x0041E270).
class AchievementGroupBase
{
  public:
    AchievementGroupBase()
    {
    }
    virtual ~AchievementGroupBase()
    {
    }
    virtual const char *GetName() const = 0;
    virtual int vf08() = 0;
    virtual AchievementGrantList *vf0C() = 0;
    virtual bool vf10(char *, char *, unsigned) = 0;
    virtual void vf14() = 0;
    virtual void vf18(AchievementService::DateRange *range) = 0;
    virtual void vf1C() = 0;
};

// A named award group, table 0x00AE5738; its scalar deleting destructor 0x0043CE30 destroys the award list
// at +0x24 (table 0x00AE570C). The comparator at 0x0043CD40 copies two 0x34-byte groups.
class AchievementGroup : public AchievementGroupBase
{
  public:
    AchievementGroup();         // 0x0043CDA0
    virtual ~AchievementGroup() // scalar deleting 0x0043CE30
    {
    }
    virtual const char *GetName() const;                     // 0x006EF100 (folded, returns +0x04)
    virtual int vf08();                                      // 0x0043A1C0
    virtual AchievementGrantList *vf0C();                   // 0x00440B50
    virtual bool vf10(char *, char *, unsigned);             // 0x0043A200
    virtual void vf14();                                     // 0x00437050
    virtual void vf18(AchievementService::DateRange *range); // 0x004397C0
    virtual void vf1C();                                     // 0x00437150
    void FUN_00439160(TxnPacket *response, int);             // 0x00439160
    char name[32];
    AchievementGrantList awards;
};

typedef char FeslUnknown_00437050_awards[offsetof(AchievementGroup, awards) == 0x24 ? 1 : -1];
typedef char FeslUnknown_00437050_size[sizeof(AchievementGroup) == 0x34 ? 1 : -1];
} // namespace Fesl
