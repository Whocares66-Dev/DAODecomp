#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// The 0x14-byte handler with vftable 0x00AE50B8 in 0x00432E20 (allocated at 0x00432EAB).
class ConnectionState3 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState3(StateMachine *owner) : ConnectionStateHandler(owner)
    {
        connected = false;
    }
    virtual void OnActivate(const void *value); // 0x00434D90: starts the network connection (DirtySDK::NetConnConnect)
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    virtual void vf0C(); // 0x00434DE0

    bool connected; // +0x10, set by OnActivate
};

typedef char ConnectionState3_size[sizeof(ConnectionState3) == 0x14 ? 1 : -1];

} // namespace Fesl
