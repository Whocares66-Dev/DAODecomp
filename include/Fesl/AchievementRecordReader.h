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
    bool FUN_004222B0(ChangeRecord *change);            // 0x004222B0
    bool FUN_004263A0(AchievementRecord *value);             // 0x004263A0

  private:
    TxnPacket *owner;
    int index;
};

typedef char AchievementCursorSize[sizeof(AchievementRecordReader) == 8 ? 1 : -1];

} // namespace Fesl
