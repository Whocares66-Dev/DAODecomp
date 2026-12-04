#pragma once
#include "Fesl/ConnectionStateHandler.h"

namespace Fesl
{

// Handler 18 (the error state) in 0x00432E20: 0x28 bytes allocated at 0x004331B8, vftable 0x00AE5280 (scalar
// deleting destructor 0x00432D50, vf0C 0x004335D0, vf14 0x00431EF0, vf18 0x00431F00).
class ConnectionState18 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState18(StateMachine *owner) : ConnectionStateHandler(owner)
    {
        active = false;
    }
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    virtual void vf0C(); // 0x004335D0
    virtual void vf14(); // 0x00431EF0 (folded with ConnectionState0's): enters state 1
    virtual void vf18(); // 0x00431F00 (folded with ConnectionState0's): enters state 2
    // The OnActivate argument: 0x00433B10 and 0x00432B80 build one (type 0) and pass it with key 0x12.
    struct Activation
    {
        __forceinline Activation() : type(0), operation(0), errorCode(0), action(0), reopenFlag(0)
        {
        }
        int type; // 0
        int operation;
        int errorCode;
        int action;
        char reopenFlag;
    };

    // The activation vf0C passes to state 1 when the closed connection is to be reopened (type 8).
    struct Reopen
    {
        int type; // 8
        char reopenFlag;
    };

    virtual void OnActivate(const void *value); // 0x00432D80: keeps a copy of the activation (or a cleared one)

    Activation activation; // +0x10
    bool active;           // +0x24
};

typedef char ConnectionState18_size[sizeof(ConnectionState18) == 0x28 ? 1 : -1];

} // namespace Fesl
