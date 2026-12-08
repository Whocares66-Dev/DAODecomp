#pragma once

namespace Fesl
{
class TxnPacket;

// The NuLoginPersona reply fields (0x90 bytes): handler 12's reply method 0x00434950 builds one on the stack with
// its constructor, inlined there (the reply, then lkey, then userId: the same reads as LoginReply's first three).
class PersonaLoginReply
{
  public:
    explicit PersonaLoginReply(TxnPacket *packet);

    TxnPacket *reply;
    char lkey[128]; // +0x04
    __int64 userId; // +0x88
};

} // namespace Fesl
