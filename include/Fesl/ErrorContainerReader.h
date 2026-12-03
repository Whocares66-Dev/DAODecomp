#pragma once

namespace Fesl
{

class TxnPacket;

// 0x00433F90 uses this cursor to read errorContainer fields.
class ErrorContainerReader
{
  public:
    // 0x004346A0 builds one on the stack over a reply.
    explicit __forceinline ErrorContainerReader(TxnPacket *reply)
    {
        index = 0;
        owner = reply;
    }
    bool FUN_00421970(char *name, int *error, int size); // 0x00421970

  private:
    TxnPacket *owner;
    int index;
};

} // namespace Fesl
