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

    StatsReader *Attach(TxnPacket *fields);       // 0x004233C0
    bool FUN_00423400(unsigned index, Stat *out); // 0x00423400

    bool ReadNext(Stat *out); // 0x004288E0: FUN_00423400(index++, out)

  private:
    TxnPacket *owner;
    unsigned count;
    unsigned index;
};

} // namespace Fesl
