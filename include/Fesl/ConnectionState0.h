#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 0 in 0x00432E20: 0x10 bytes, vftable 0x00AE4C38 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers). Handler 18 (ConnectionState18, 0x00AE5280) has the same vf14/vf18 pointers.
class ConnectionState0 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState0(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnActivate(const void *arg)
    {
    }
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf14(); // 0x00431EF0: enters state 1
    virtual void vf18(); // 0x00431F00: enters state 2
};

typedef char ConnectionState0_size[sizeof(ConnectionState0) == 0x10 ? 1 : -1];

} // namespace Fesl
