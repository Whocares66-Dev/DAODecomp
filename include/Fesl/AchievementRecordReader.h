#pragma once

namespace Fesl
{

class TxnPacket;
struct AchievementRecord;
struct ChangeRecord;

// Cursor for reading the achievement records in a response.
class AchievementRecordReader
{
  public:
    explicit AchievementRecordReader(TxnPacket *owner); // 0x0041CCF0
    bool ReadNextChange(ChangeRecord *change);          // 0x004222B0
    bool ReadNextAchievement(AchievementRecord *value); // 0x004263A0

  protected:
    // NextChunkReader sets both cursor fields in its own constructor.
    AchievementRecordReader()
    {
    }
    TxnPacket *owner;
    int index;
};

} // namespace Fesl
