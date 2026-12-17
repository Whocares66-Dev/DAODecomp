#pragma once
#include "Fesl/Collection.h"
#include "Fesl/FeslUnknown_00437050.h"

namespace Fesl
{
// 0x00440070 constructs the list at manager +0x60, with table 0x00AE5760.
class AchievementGroupList : public NamedCollection<AchievementGroup>
{
  public:
    AchievementGroupList()
    {
    }
    virtual ~AchievementGroupList() // scalar deleting 0x00440040
    {
    }
    virtual unsigned Count() const;                   // 0x0043FB10
    virtual AchievementGroup *Find(const char *name); // 0x00438280
    virtual AchievementGroup *At(int index);          // 0x00438D40
    virtual void Sort(Compare compare);               // 0x0043FAD0
    static Compare s_compare; // 0x00BF1E04: the comparison Sort uses, the default restored after each sort

    eastl::list<AchievementGroup> values;
};
} // namespace Fesl
