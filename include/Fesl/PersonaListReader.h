#pragma once

namespace Fesl
{

class TxnPacket;

// 0x00437460 and its peers read persona strings through this cursor.
class PersonaListReader
{
  public:
    PersonaListReader *Init(TxnPacket *fields); // 0x00421AE0
    bool ReadNext(char *out, int size);         // 0x00421B20
    void Reset()
    {
        index = 0;
    }

  private:
    TxnPacket *owner;
    int index;
    int count;
};

} // namespace Fesl
