#pragma once

namespace Fesl
{

class TxnPacket;
struct AchievementDefinitionRecord;
struct AchievementDefPacket;
struct AchievementGroupDefinition;
struct AchievementHistoryPacket;

// The next-chunk cursor constructed by 0x00422230.
class NextChunkReader
{
  public:
    explicit NextChunkReader(TxnPacket *fields); // 0x00422230

    bool ReadNextAchievementDef(AchievementDefPacket *value);    // 0x00421FF0
    bool ReadNextDefinition(AchievementDefinitionRecord *value); // 0x004261B0
    bool ReadNextGroupDef(AchievementGroupDefinition *value);    // 0x00422120
    bool ReadNextHistory(AchievementHistoryPacket *value);       // 0x00426520
    bool ReadNextGroupHistory(AchievementHistoryPacket *value);  // 0x00426790

  private:
    TxnPacket *owner;
    int index;
    bool nextChunk;
};

} // namespace Fesl
