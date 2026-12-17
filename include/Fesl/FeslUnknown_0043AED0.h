#pragma once
#include "Fesl/Collection.h"
#include "Fesl/FeslUnknown_00436F30.h"
namespace Fesl
{
// Named group of awards with the collection table at 0x00AE570C.
class AchievementGrantList : public NamedCollection<AchievementGrant>
{
  public:
    AchievementGrantList()
    {
    }
    virtual ~AchievementGrantList() // scalar deleting 0x0043C0A0
    {
    }
    virtual unsigned Count() const;                   // 0x0043FB10
    virtual AchievementGrant *Find(const char *name); // 0x00438280
    virtual AchievementGrant *At(int index);          // 0x00438D40
    virtual void Sort(Compare compare);               // 0x0043AED0
    static Compare s_compare; // 0x00BF1E00: the comparison Sort uses, the default restored after each sort

    eastl::list<AchievementGrant> values;
};
} // namespace Fesl
