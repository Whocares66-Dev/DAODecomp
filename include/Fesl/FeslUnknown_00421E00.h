#pragma once

namespace Fesl
{

class TxnPacket;

// The reader keeps its tag buffer pointer at +0 and up to 256 bytes of text at
// +4.
class FeslUnknown_00421E00
{
  public:
    FeslUnknown_00421E00 *FUN_00421E00(TxnPacket *fields); // 0x00421E00

  private:
    TxnPacket *owner;
    unsigned char value[256];
};

} // namespace Fesl
