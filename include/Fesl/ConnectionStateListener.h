#pragma once

class TransactorImpl;

namespace Fesl
{

// Abstract connection-state listener the session dispatcher (ConnectionStateMachine) implements at +0x2C. Its
// vftable folds with FeslUnknown_0041D440's (0x00AE1A8C: destructor 0x0041D440, one pure slot), but its slot 1
// takes three arguments (the override 0x00433C50 returns with `ret 0xC`). The destructor is inlined by
// 0x00435250.
class ConnectionStateListener
{
  public:
    ConnectionStateListener()
    {
    }
    virtual ~ConnectionStateListener()
    {
    }
    virtual void OnStateChange(int state, TransactorImpl *connection, int *error) = 0; // slot 1
};

typedef char ConnectionStateListener_size[sizeof(ConnectionStateListener) == 4 ? 1 : -1];

} // namespace Fesl
