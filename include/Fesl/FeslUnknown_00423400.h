#pragma once

namespace Fesl
{
class FeslUnknown_0041F960;

// Indexes the stats.%d fields of a tag buffer.
class FeslUnknown_00423400
{
  public:
    struct Stat
    {
        char key[0x40];
        float value;
        char text[0x100];
    };

    FeslUnknown_00423400 *FUN_004233C0(FeslUnknown_0041F960 *fields); // 0x004233C0
    bool FUN_00423400(unsigned index, Stat *out);                     // 0x00423400

    void FUN_004288E0(Stat *out); // 0x004288E0

  private:
    FeslUnknown_0041F960 *owner;
    unsigned count;
    unsigned index;
};

} // namespace Fesl
