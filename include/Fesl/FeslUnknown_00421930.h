#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;
struct FeslUnknown_00421B90;

// 0x00435EC0 uses this cursor to collect countryList records.
class FeslUnknown_00421930
{
  public:
    FeslUnknown_00421930 *FUN_00421930(FeslUnknown_0041F960 *fields); // 0x00421930
    bool FUN_00425C30(FeslUnknown_00421B90 *record);                  // 0x00425C30

  private:
    FeslUnknown_0041F960 *owner;
    int index;
    int count;
};

} // namespace Fesl
