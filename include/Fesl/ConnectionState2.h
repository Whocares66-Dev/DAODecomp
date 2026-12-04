#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 2 in 0x00432E20: 0x10 bytes, vftable 0x00AE4CE8 (scalar deleting destructor 0x004322C0, shared).
class ConnectionState2 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState2(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    // 0x00431CB0: resets the title's registration list, then enters state 4.
    virtual void OnActivate(const void *arg);
};

typedef char ConnectionState2_size[sizeof(ConnectionState2) == 0x10 ? 1 : -1];

} // namespace Fesl
