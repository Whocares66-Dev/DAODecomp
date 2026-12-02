#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;
struct FeslUnknown_00421F70;
struct FeslUnknown_00422280;

// Cursor for reading the achievement records in a response.
class FeslUnknown_0041CCF0
{
  public:
    explicit FeslUnknown_0041CCF0(FeslUnknown_0041F960 *owner); // 0x0041CCF0
    bool FUN_004222B0(FeslUnknown_00422280 *change);            // 0x004222B0
    bool FUN_004263A0(FeslUnknown_00421F70 *value);             // 0x004263A0

  private:
    FeslUnknown_0041F960 *owner;
    int index;
};

typedef char AchievementCursorSize[sizeof(FeslUnknown_0041CCF0) == 8 ? 1 : -1];

} // namespace Fesl
