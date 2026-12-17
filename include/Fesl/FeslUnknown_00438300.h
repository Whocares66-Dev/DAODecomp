#pragma once
#include "Fesl/Collection.h"
#include "Fesl/FeslUnknown_004371B0.h"
namespace Fesl
{
// Table 0x00AE5720 extends the collection interface with a name/owner lookup.
class AchievementAwardList : public NamedCollection<AchievementAward>
{
  public:
    AchievementAwardList()
    {
    }
    virtual ~AchievementAwardList() // scalar deleting 0x0043C0D0
    {
    }
    virtual unsigned Count() const;                   // 0x0043FB10
    virtual AchievementAward *Find(const char *name); // 0x00438280
    virtual AchievementAward *At(int index);          // 0x00438D40
    virtual void Sort(Compare compare);               // 0x0043AF10
    static Compare s_compare; // 0x00BF1E08: the comparison Sort uses, the default restored after each sort
    virtual AchievementAward *FindOwned(const char *name, __int64 id); // 0x00438300

    eastl::list<AchievementAward> values;
};
} // namespace Fesl
