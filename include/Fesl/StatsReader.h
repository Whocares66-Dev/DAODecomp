#pragma once

namespace Fesl
{
class TxnPacket;

// Indexes the stats.%d fields of a tag buffer.
class StatsReader
{
  public:
    struct Stat
    {
        char key[0x40];
        float value;
        char text[0x100];
    };

    StatsReader *FUN_004233C0(TxnPacket *fields); // 0x004233C0
    bool FUN_00423400(unsigned index, Stat *out);                     // 0x00423400

    void FUN_004288E0(Stat *out); // 0x004288E0

  private:
    TxnPacket *owner;
    unsigned count;
    unsigned index;
};

} // namespace Fesl
