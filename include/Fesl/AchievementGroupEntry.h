#pragma once
#include "Fesl/FeslDateTime.h"
#include "Fesl/AttributedRecord.h"
#include "Fesl/AchievementDefinitionEntry.h"
#include <EASTL/string.h>
#include <EASTL/vector_map.h>

namespace Fesl
{
// Table 0x00AE5758. The map at +0x40 stores 0x88-byte string/value pairs.
class AchievementGroupEntry : public AttributedRecord
{
  public:
    AchievementGroupEntry();                                                      // 0x0043C330
    AchievementGroupEntry(const AchievementGroupEntry &);                         // 0x00440760
    virtual ~AchievementGroupEntry();                                             // 0x0043CE70
    AchievementDefinitionEntry *GetEntryByIndex(int index);                       // 0x00437BF0
    AchievementDefinitionEntry *FindEntry(const char *key);                       // 0x00439AD0
    bool GetEntryAttribute(int index, const char *key, char *out, unsigned size); // 0x00439A80
    void PruneInactiveEntries();                                                  // 0x004407C0
    void InsertEntry(const AchievementDefinitionEntry &);                         // 0x00440D80
    void UpdateEntry(const AchievementDefinitionEntry *input);                    // 0x0043CF10
    int indexed;
    eastl::vector_map<eastl::string, AchievementDefinitionEntry> entries;
};
typedef eastl::vector_map<eastl::string, AchievementGroupEntry> GroupMap;
} // namespace Fesl
