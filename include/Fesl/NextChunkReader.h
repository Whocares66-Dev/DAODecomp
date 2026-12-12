#pragma once

#include "Fesl/AchievementRecordReader.h"

namespace Fesl
{

class TxnPacket;
struct AchievementDefinitionRecord;
struct AchievementDefPacket;
struct AchievementGroupDefinition;
struct AchievementHistoryPacket;

// 0x00422230 initializes the shared owner and index, then the next-chunk flag.
// 0x0043BBD0 passes this cursor to AchievementRecordReader::ReadNextAchievement.
class NextChunkReader : public AchievementRecordReader
{
  public:
    explicit NextChunkReader(TxnPacket *fields); // 0x00422230

    bool ReadNextAchievementDef(AchievementDefPacket *value);    // 0x00421FF0
    bool ReadNextDefinition(AchievementDefinitionRecord *value); // 0x004261B0
    bool ReadNextGroupDef(AchievementGroupDefinition *value);    // 0x00422120
    bool ReadNextHistory(AchievementHistoryPacket *value);       // 0x00426520
    bool ReadNextGroupHistory(AchievementHistoryPacket *value);  // 0x00426790

  private:
    bool nextChunk;
};

} // namespace Fesl
