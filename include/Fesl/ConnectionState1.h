#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 1 in 0x00432E20: 0x10 bytes, vftable 0x00AE4C90 (scalar deleting destructor 0x004322C0, shared).
class ConnectionState1 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState1(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    // 0x00431C80: resets the title's registration list, then enters state 3 with arg.
    virtual void OnActivate(const void *arg);
};

typedef char ConnectionState1_size[sizeof(ConnectionState1) == 0x10 ? 1 : -1];

} // namespace Fesl
