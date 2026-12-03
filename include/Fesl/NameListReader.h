#pragma once

namespace Fesl
{

class TxnPacket;

// 0x004365F0 uses this cursor to read the names list.
class NameListReader
{
  public:
    NameListReader *FUN_00421A30(TxnPacket *fields); // 0x00421A30
    bool FUN_00421A70(char *out, int size);                           // 0x00421A70

  private:
    TxnPacket *owner;
    int index;
    int count;
};

} // namespace Fesl
