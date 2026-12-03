#pragma once

class TransactorImpl;

namespace Fesl
{

class ConnectionStateListener;

// Abstract notification source at vftable 0x00AE1C00.
class ConnectionStateSource
{
  public:
    virtual __forceinline ~ConnectionStateSource()
    {
    } // 0x00423600 (scalar deleting)
    virtual int GetValue() const = 0;
    virtual void FUN_00423500(int state, int *error) = 0;
    virtual void FUN_00423550(ConnectionStateListener *listener, TransactorImpl *connection) = 0;
    virtual void FUN_00423580(ConnectionStateListener *listener) = 0;
};

} // namespace Fesl
