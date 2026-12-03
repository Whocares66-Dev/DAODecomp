#pragma once

#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_00421660.h"
#include "Fesl/FeslUnknown_00431180.h"

namespace Fesl
{

class TxnPacket;
struct LegacyCommand;

// The FESL system ("fsys") transaction handler: Hello, Ping, Goodbye, Suicide, MemCheck and GetPingSites (command
// table 0x00422740). The factory 0x00427400 allocates 0x14 bytes: primary vftable 0x00AE3A20 (9 slots), the
// FeslUnknown_00421660 base at +4 (vftable 0x00AE3A10, hub at +8), the FeslUnknown_0041D440 base at +0xC (vftable
// 0x00AE3A08) and two flags at +0x10. 0x0042EB10 (slot 3) registers 0x00427480/0x00427490 with the transactor.
class SystemService : public FeslUnknown_00431180, public FeslUnknown_00421660, public FeslUnknown_0041D440
{
  public:
    virtual int vf00();                                        // slot 0, 0x00428460 (folded): the hub's transactor
    virtual LegacyCommand * vf04(TxnPacket *fields); // slot 1, 0x00426FE0
    virtual ~SystemService();                           // slot 2, 0x00427390 (scalar deleting)
    virtual void FUN_0042EB10(); // slot 3, 0x0042EB10: registers 0x00427480/0x00427490 with the transactor
    virtual void Hello(TxnPacket *fields, const char *clientString, const char *sku, const char *locale, const char *clientVersion, const char *sdkVersion, const char *clientPlatform, const char *clientType); // slot 4, 0x004271B0 (ret 0x20)
    // slot 5, 0x004272A0: builds the "fsys" Goodbye request (reason 5 selects a second reason string).
    virtual void Goodbye(TxnPacket *receiver, int reasonCode, const char *message);
    virtual void vf18(TxnPacket *fields); // slot 6, 0x00427360
    virtual void vf1C(TxnPacket *p); // slot 7, 0x00427300
    virtual void Ping(TxnPacket *txn); // slot 8, 0x00427330 (Ping)

    void FUN_00427090(void *value);                    // 0x00427090
    void FUN_00427130(void *value);                    // 0x00427130
    void FUN_004274A0(TxnPacket *response); // 0x004274A0 (MemCheck)

    bool unk10; // +0x10
    bool unk11; // +0x11 (set once the first MemCheck result was sent)
};

} // namespace Fesl
