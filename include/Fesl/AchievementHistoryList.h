#pragma once

#include "Fesl/AchievementHistoryEntry.h"
#include "Fesl/Collection.h"

namespace Fesl
{
// The award history subobject starts at +0x64 and installs the 0x00AE5664 table.
class AchievementHistoryList : public Collection<AchievementHistoryEntry>
{
  public:
    virtual ~AchievementHistoryList() // inlined; scalar deleting 0x00438F80
    {
    }
    virtual unsigned Count() const;                 // 0x0043FB10
    virtual AchievementHistoryEntry *At(int index); // 0x00438D40
    virtual void Sort(Compare compare);             // 0x004383A0
    static Compare s_compare; // 0x00BF1E0C: the comparison Sort uses, the default restored after each sort

    eastl::list<AchievementHistoryEntry> values;
};
} // namespace Fesl
