#pragma once

namespace Fesl
{

class TxnPacket;

// 0x00437460 and its peers read persona strings through this cursor.
class PersonaListReader
{
  public:
    PersonaListReader *FUN_00421AE0(TxnPacket *fields); // 0x00421AE0
    bool FUN_00421B20(char *out, int size);                           // 0x00421B20

  private:
    TxnPacket *owner;
    int index;
    int count;
};

} // namespace Fesl
