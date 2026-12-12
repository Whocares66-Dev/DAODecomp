#pragma once

#include "Fesl/ConnectionStateListener.h"
#include "Fesl/HubService.h"
#include "Fesl/TxnService.h"

namespace Fesl
{

class TxnPacket;
struct LegacyCommand;

// The FESL system ("fsys") transaction handler: Hello, Ping, Goodbye, Suicide, MemCheck and GetPingSites (command
// table 0x00422740). The factory 0x00427400 allocates 0x14 bytes: primary vftable 0x00AE3A20 (9 slots), the
// HubService base at +4 (vftable 0x00AE3A10, hub at +8), the ConnectionStateListener base at +0xC (vftable
// 0x00AE3A08) and two flags at +0x10. 0x0042EB10 (slot 3) registers 0x00427480/0x00427490 with the transactor.
class SystemService : public TxnService, public HubService, public ConnectionStateListener
{
  public:
    // The factory 0x00427400 inlines the construction: the flags, then the shared command table (0x00422740).
    explicit __forceinline SystemService(::ServiceHubImpl *owner);
    static __forceinline void *operator new(size_t size)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        return DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(size, 0) : malloc(size);
    }

    virtual ::TransactorImpl *vf00();               // slot 0, 0x00428460 (folded): the hub's transactor
    virtual LegacyCommand *vf04(TxnPacket *fields); // slot 1, 0x00426FE0
    virtual ~SystemService();                       // slot 2: scalar deleting 0x00427390
    virtual void RegisterHandlers(); // slot 3, 0x0042EB10: registers 0x00427480/0x00427490 with the transactor
    virtual void Hello(TxnPacket *fields, const char *clientString, const char *sku, const char *locale,
                       const char *clientVersion, const char *sdkVersion, const char *clientPlatform,
                       const char *clientType); // slot 4, 0x004271B0 (ret 0x20)
    // slot 5, 0x004272A0: builds the "fsys" Goodbye request (reason 5 selects a second reason string).
    virtual void Goodbye(TxnPacket *receiver, int reasonCode, const char *message);
    virtual void vf18(TxnPacket *fields); // slot 6, 0x00427360
    virtual void vf1C(TxnPacket *p);      // slot 7, 0x00427300
    virtual void Ping(TxnPacket *txn);    // slot 8, 0x00427330 (Ping)

    // ConnectionStateListener slot 1 (0x0042E9D0): once connected (state 3), says Hello.
    virtual void OnStateChange(int state, TransactorImpl *connection, int *error);

    void FUN_00422740();                      // 0x00422740: fills the shared "fsys" command table once
    void HandlePing(TxnPacket *value);        // 0x00427090
    void HandleGoodbye(TxnPacket *owner);     // 0x00427130
    void HandleMemCheck(TxnPacket *response); // 0x004274A0 (MemCheck)
    // 0x0042C050: applies the Hello reply (server time, theater and messenger hosts, domain partition, connection
    // timeout); reached through the SendRaw callback 0x0042C2B0 that 0x0042E9D0 passes.
    void HandleHelloResponse(TxnPacket *fields);

    bool helloDone;    // +0x10, set by 0x0042C050 once the Hello reply was applied
    bool memCheckDone; // +0x11, set by 0x004274A0 once the first MemCheck result was sent
};

} // namespace Fesl

Fesl::SystemService *FUN_00427400(::ServiceHubImpl *hub); // 0x00427400: allocates and constructs the handler
