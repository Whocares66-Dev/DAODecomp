#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// The reader keeps its tag buffer pointer at +0 and up to 256 bytes of text at
// +4.
class FeslUnknown_00421E00
{
  public:
    FeslUnknown_00421E00 *FUN_00421E00(FeslUnknown_0041F960 *fields); // 0x00421E00

  private:
    FeslUnknown_0041F960 *owner;
    unsigned char value[256];
};

} // namespace Fesl
