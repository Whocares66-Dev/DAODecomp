#pragma once

#include "Fesl/FeslAlloc.h"
#include "Fesl/StateMachine.h"
#include "Fesl/ConnectionStateListener.h"
#include "Fesl/ListenerList.h"

class ServiceHubImpl;

namespace Fesl
{
class ConnectionSession;

// 0x00435190 constructs the dispatcher, the +0x2C listener base and the
// +0x30 callback list. 0x00435AA0 allocates 0x1B8 bytes for this object.
class ConnectionStateMachine : public StateMachine, public ConnectionStateListener
{
  public:
    ConnectionStateMachine(::ServiceHubImpl *hub, unsigned flags);                 // 0x00435190
    virtual ~ConnectionStateMachine();                                             // 0x00435250
    virtual void EnterState(unsigned key, int arg);                                // 0x00431AA0
    virtual void OnStateChange(int state, TransactorImpl *connection, int *error); // 0x00433C50 (slot 1 of 0x00AE54A4)
    void ReportError(int error, int severity, int category, const char *message);  // 0x00433B10
    void NotifyOperationError(int op,
                              int error); // 0x00432700: reports the error and tells the listeners which step failed
    void EndSession();                    // 0x00433EC0: ends an active session, tells the state listeners (slot 7)
    // 0x00431A30: keeps text at +0x84 and forwards (name, id) to the hub's managers[5].
    void SetAccountSession(const char *text, const char *name, __int64 id);
    // The listeners the connection events go to: the override list when one is set.
    __forceinline ListenerList *GetListeners()
    {
        return overrideListeners ? overrideListeners : &listeners;
    }
    void ReenterState(); // 0x00431AB0: re-enters state 0x10 or 0x12 from the active handler states 7..15

    // 0x00433370: refreshes the registrar, tells the state listeners (slot 1) and hands over to the listener of
    // kind 5 (its slot 11), or enters state 0.
    int StartSession();

    static __forceinline void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }
    // The scalar deleting destructor 0x00435C30 frees 0x1B8 bytes through FESL::Free.
    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    ListenerList listeners;
    ListenerList *overrideListeners;
    int connectionState;
    int networkState;
    ConnectionSession *session; // +0x7C, 0x930 bytes built by 0x00435070
    ::ServiceHubImpl *hub;      // +0x80, the first constructor argument (DAT_00C1D9E4 from 0x004310B0)
    union {
        char text84First;  // +0x84, cleared by 0x00433B10
        char text84[0x80]; // +0x84, filled by 0x00431A30
    };
    char tosVersion[0x20];   // +0x104, cleared by the constructor 0x00435190
    int pendingOps;          // +0x124
    bool closing;            // +0x128, set while closing; 0x00433C50 ignores errors then
    bool transportConnected; // +0x129, set when the FESL connection reports state 4
    char authBypassed;       // +0x12A, cleared by 0x00433B10
    char reserved12B;
    unsigned flags12C;       // +0x12C, the second constructor argument; bit 0 keeps the network up (0x00431F40)
    unsigned connectionMode; // +0x130
    char sessionText[0x80];  // +0x134
    bool keepNetworkUp;      // +0x1B4
};
typedef char ConnectionDispatcherOffset[offsetof(ConnectionStateMachine, listeners) == 0x30 ? 1 : -1];
typedef char ConnectionDispatcherSize[sizeof(ConnectionStateMachine) == 0x1B8 ? 1 : -1];
} // namespace Fesl
