#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 17 in 0x00432E20: 0x10 bytes, vftable 0x00AE5008 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers; vf50 is the folded no-op 0x005BDCF0).
class ConnectionState17 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState17(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnActivate(const void *arg)
    {
    }
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf18(); // 0x00431EC0: enters state 4
    virtual void vf50()
    {
    }
};

typedef char ConnectionState17_size[sizeof(ConnectionState17) == 0x10 ? 1 : -1];

} // namespace Fesl
