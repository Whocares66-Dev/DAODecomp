#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 4 in 0x00432E20: 0x14 bytes, vftable 0x00AE5110 (scalar deleting destructor 0x00432DF0, folded with
// handler 3's).
class ConnectionState4 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState4(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnActivate(
        const void *arg); // 0x00431F70: connects the network unless already in state 5, enters state 5
    virtual void OnDeactivate(unsigned nextKey)
    {
    }

    int connectArg;
};

typedef char ConnectionState4_size[sizeof(ConnectionState4) == 0x14 ? 1 : -1];

} // namespace Fesl
