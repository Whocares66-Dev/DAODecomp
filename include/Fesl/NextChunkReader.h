#pragma once

namespace Fesl
{

class TxnPacket;
struct FeslUnknown_00421FB0;
struct FeslUnknown_00426370;
struct AchievementGroupDefinition;
struct FeslUnknown_004221B0;

// The next-chunk cursor constructed by 0x00422230.
class NextChunkReader
{
  public:
    explicit NextChunkReader(TxnPacket *fields); // 0x00422230

    bool FUN_00421FF0(FeslUnknown_00426370 *value);       // 0x00421FF0
    bool FUN_004261B0(FeslUnknown_00421FB0 *value);       // 0x004261B0
    bool FUN_00422120(AchievementGroupDefinition *value); // 0x00422120
    bool FUN_00426520(FeslUnknown_004221B0 *value);       // 0x00426520
    bool FUN_00426790(FeslUnknown_004221B0 *value);       // 0x00426790

  private:
    TxnPacket *owner;
    int index;
    bool nextChunk;
};

} // namespace Fesl
