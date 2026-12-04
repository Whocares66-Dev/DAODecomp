#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// The 0x10-byte handler with vftable 0x00AE4D40 in 0x00432E20 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers). It adds no members.
class ConnectionState5 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState5(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    // 0x004340E0: asks the connection's state listeners to finish (slot 5); once none is busy, enters state 0x11.
    virtual void OnActivate(const void *value);
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
};

typedef char ConnectionState5_size[sizeof(ConnectionState5) == 0x10 ? 1 : -1];

} // namespace Fesl
