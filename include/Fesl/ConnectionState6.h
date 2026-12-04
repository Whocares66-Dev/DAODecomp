#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 6 in 0x00432E20: 0x10 bytes, vftable 0x00AE4D98 (OnDeactivate is the folded one-argument no-op).
class ConnectionState6 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState6(StateMachine *owner) : ConnectionStateHandler(owner)
    {
    }
    virtual void OnActivate(const void *arg); // 0x00431CE0
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf20(); // 0x00431D30: the FESL connection reached state 4
};

typedef char ConnectionState6_size[sizeof(ConnectionState6) == 0x10 ? 1 : -1];

} // namespace Fesl
