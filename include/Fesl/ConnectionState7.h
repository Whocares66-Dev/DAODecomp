#pragma once
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/LoginCredentials.h"

namespace Fesl
{
class TxnPacket;

// Handler 7 in 0x00432E20: 0x4C0 bytes allocated at 0x00432F5A, vftable 0x00AE5178 (scalar deleting
// destructor 0x00432860, OnActivate 0x00435DE0, vf38 0x00435EA0, vf4C 0x00433400).
class ConnectionState7 : public ConnectionStateHandler
{
  public:
    explicit __forceinline ConnectionState7(StateMachine *owner) : ConnectionStateHandler(owner), pendingRequestId(0)
    {
    }
    virtual void OnActivate(const void *value); // 0x00435DE0
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    virtual void vf38(const char *nuid, const char *password, const char *info, char encrypted); // 0x00435EA0
    virtual void vf4C();                                                                         // 0x00433400
    virtual void vf10(); // 0x00431D60: enters state 9

    // 0x00435360: sends the login (by info, else by nuid and password) unless one is pending, keeps the request
    // id in unk4B8 and the credentials in `data`; the reply goes to 0x004341F0.
    void FUN_00435360(const char *nuid, const char *password, const char *info, char encrypted, const char *tos);
    void FUN_004341F0(TxnPacket *response, int unused); // 0x004341F0

    LoginCredentials data; // +0x10
    int pendingRequestId;  // +0x4B8, cleared by 0x00435DE0
    int reserved4BC;
};

typedef char ConnectionState7_size[sizeof(ConnectionState7) == 0x4C0 ? 1 : -1];

} // namespace Fesl
