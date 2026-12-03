#pragma once

namespace Fesl
{

class TxnPacket;

// 0x004365F0 uses this cursor to read the names list.
class NameListReader
{
  public:
    NameListReader *Init(TxnPacket *fields); // 0x00421A30
    bool ReadNext(char *out, int size);      // 0x00421A70

  private:
    TxnPacket *owner;
    int index;
    int count;
};

} // namespace Fesl
