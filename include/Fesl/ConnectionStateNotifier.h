#pragma once

#include "Fesl/ConnectionStateSource.h"
#include "Fesl/ConnectionStateListener.h"

namespace Fesl
{

// Vftable 0x00AE32A4, inline table+0x08, eight entries of eight bytes.
class ConnectionStateNotifier : public ConnectionStateSource
{
  public:
    ConnectionStateNotifier();

    virtual int GetValue() const;
    // 0x00423500: on a change of state, tells every registered listener (OnStateChange).
    virtual void NotifyStateChange(int state, int *error);
    virtual void AddListener(ConnectionStateListener *listener, TransactorImpl *connection); // 0x00423550
    virtual void RemoveListener(ConnectionStateListener *listener);                          // 0x00423580

    static void operator delete(void *memory);

  private:
    struct Entry
    {
        ConnectionStateListener *listener;
        TransactorImpl *connection;

        __forceinline Entry() : listener(0), connection(0)
        {
        }
    };

    int currentValue;
    Entry entries[8];
};

typedef char ConnectionStateNotifier_size[sizeof(ConnectionStateNotifier) == 0x48 ? 1 : -1];

ConnectionStateNotifier *FUN_00423620(); // 0x00423620: allocates and constructs one (TransactorImpl's +0x33C0)

} // namespace Fesl
