#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 15 in 0x00432E20: 0x10 bytes, vftable 0x00AE4FB0 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers).
class ConnectionState15 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState15(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnActivate(const void *arg); // 0x00433580: tells the connection's state listeners (slot 4)
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf0C(); // 0x00434B90
};

typedef char ConnectionState15_size[sizeof(ConnectionState15) == 0x10 ? 1 : -1];

} // namespace Fesl
