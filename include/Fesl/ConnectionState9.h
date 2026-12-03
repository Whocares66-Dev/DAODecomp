#pragma once

#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{
class TxnPacket;

// Handler 9 in 0x00432E20: 0x10 bytes allocated at 0x00432FFB, table 0x00AE4DF0. It adds no members.
class ConnectionState9 : public ConnectionStateHandler
{
  public:
    virtual ~ConnectionState9();             // 0x004322C0 (scalar deleting, shared)
    virtual void OnActivate(int value);          // 0x00436800
    virtual void OnDeactivate(unsigned nextKey); // 0x00433870
    virtual void vf28(int value);                // 0x004328C0
    virtual void vf4C();                         // 0x00436370: calls FUN_004362D0
    virtual void vf50();                         // 0x00431E30

    void FUN_00435EC0(TxnPacket *response, int unused); // 0x00435EC0
    void FUN_004362D0();                                           // 0x004362D0
};

typedef char ConnectionState9_size[sizeof(ConnectionState9) == 0x10 ? 1 : -1];
} // namespace Fesl
