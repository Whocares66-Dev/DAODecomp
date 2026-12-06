#pragma once

class TransactorImpl;

namespace Fesl
{

class ConnectionStateListener;

// Abstract notification source at vftable 0x00AE1C00.
class ConnectionStateSource
{
  public:
    ConnectionStateSource();
    virtual ~ConnectionStateSource(); // 0x00423600 (scalar deleting)
    virtual int GetValue() const = 0;
    virtual void NotifyStateChange(int state, int *error) = 0;
    virtual void AddListener(ConnectionStateListener *listener, TransactorImpl *connection) = 0;
    virtual void RemoveListener(ConnectionStateListener *listener) = 0;
};

} // namespace Fesl
