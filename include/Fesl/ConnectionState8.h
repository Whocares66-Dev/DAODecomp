#pragma once

#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/FeslUnknown_004311F0.h"
#include <stddef.h>

namespace Fesl
{
class TxnPacket;
// Handler 8 in 0x00432E20, allocated at 0x00432FAA, table 0x00AE51D0 (scalar deleting destructor 0x00432890).
class ConnectionState8 : public ConnectionStateHandler
{
  public:
    // The OnActivate argument: type 3 with the login to keep.
    struct Activation
    {
        int type; // 3
        FeslUnknown_004311F0 login;
    };

    explicit __forceinline ConnectionState8(StateMachine *owner) : ConnectionStateHandler(owner), type(3)
    {
    }
    virtual void OnActivate(int value);         // 0x00433420
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    virtual void vf3C(int value); // 0x00435480
    virtual void vf4C();          // 0x00433470
    virtual void vf50();          // 0x00431E30: enters state 7

    void FUN_00434480(TxnPacket *response, int unused); // 0x00434480

    int type;
    FeslUnknown_004311F0 data;
};
typedef char ConnectionHandlerSize[sizeof(ConnectionState8) == 0x4BC ? 1 : -1];
} // namespace Fesl
