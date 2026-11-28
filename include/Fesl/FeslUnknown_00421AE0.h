#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// 0x00437460 and its peers read persona strings through this cursor.
class FeslUnknown_00421AE0
{
  public:
    FeslUnknown_00421AE0 *FUN_00421AE0(FeslUnknown_0041F960 *fields); // 0x00421AE0
    bool FUN_00421B20(char *out, int size);                           // 0x00421B20

  private:
    FeslUnknown_0041F960 *owner;
    int index;
    int count;
};

} // namespace Fesl
