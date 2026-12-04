#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 16 in 0x00432E20: 0x18 bytes, vftable 0x00AE5060 (scalar deleting destructor 0x00432CE0).
class ConnectionState16 : public ConnectionStateHandler
{
  public:
    // The OnActivate argument: type 1 carries the word kept in reason.
    struct Activation
    {
        int type;
        int reason;
    };

    explicit __forceinline ConnectionState16(StateMachine *owner) : ConnectionStateHandler(owner)
    {
        reason = 0;
        pending = false;
    }
    virtual void OnActivate(const void *value); // 0x00432D10: enters dispatcher state 3, keeps the activation's +4 word
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf0C(); // 0x004335A0: tells the listeners once (OnAuthNotReady)
    virtual void vf1C(); // 0x00431ED0: flags the dispatcher (+0x12A) and enters state 7

    int reason;   // +0x10, from the activation argument
    bool pending; // +0x14, set by OnActivate, cleared by vf0C
};

typedef char ConnectionState16_size[sizeof(ConnectionState16) == 0x18 ? 1 : -1];

} // namespace Fesl
