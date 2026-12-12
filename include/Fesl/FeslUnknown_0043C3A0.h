#pragma once

#include "Fesl/FeslUnknown_00439950.h"
#include "Fesl/FeslDateTime.h"

namespace Fesl
{
// 0x0043C3A0 copies the 0x78-byte mapped value of the inner vector_map.
class AchievementDefinitionEntry : public AttributedRecord
{
  public:
    AchievementDefinitionEntry();
    void SetField(int type, char *value);                                      // 0x00437580
    AchievementDefinitionEntry(const AchievementDefinitionEntry &);            // 0x0043C3A0
    AchievementDefinitionEntry &operator=(const AchievementDefinitionEntry &); // 0x0043C430
    virtual ~AchievementDefinitionEntry()                                      // 0x00439BC0
    {
    }
    char key[32];
    int points;
    int awardIndex;
    int count;
    FeslDateTime date;
    bool binary;
};
} // namespace Fesl
