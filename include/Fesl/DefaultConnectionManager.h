#pragma once

#include "Fesl/ConnectionManagerImpl.h"

class ServiceHubImpl;

namespace Fesl
{
// 0x00435AA0 allocates 0xA8 bytes and installs vftable 0x00AE53F0.
class DefaultConnectionManager : public ConnectionManagerImpl
{
  public:
    explicit __forceinline DefaultConnectionManager(ConnectionStateMachine *dispatcher)
        : ConnectionManagerImpl(dispatcher)
    {
    }
    virtual ~DefaultConnectionManager() // 0x00434D60 (scalar deleting)
    {
    }
    virtual void RegisterStates(); // 0x00432E20
    virtual int vf36();            // 0x00431F10
    virtual void vf37();           // 0x00431F40

    // 0x00435AA0: creates the connection manager (and its state machine) for the hub, registers the states and
    // starts the state machine; 0 or an error. 0x00434FD0 shuts it down and deletes both.
    static int FUN_00435AA0(::ServiceHubImpl *hub, unsigned flags);
    static void FUN_00434FD0();
};
typedef char ConnectionImplSize[sizeof(DefaultConnectionManager) == 0xA8 ? 1 : -1];
} // namespace Fesl
