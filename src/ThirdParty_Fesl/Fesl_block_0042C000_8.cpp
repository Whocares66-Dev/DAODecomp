// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TheaterService.h"
#include "Fesl/TxnPacket.h"
struct Owner;
struct Entry;
struct FeslBuf
{
    char pad0[0x18];
    unsigned unk18;
    void Reset();
    void FUN_00424690(const char *, const char *);
    void FUN_00424580(const char *, unsigned);
};
struct FeslContext
{
    void FUN_0042CE70(FeslBuf *, Owner *, unsigned);
    void FUN_004285A0(FeslBuf *, Entry *, unsigned);
    void FUN_0042D230(FeslBuf *, Owner *, unsigned, Entry *, unsigned, unsigned);
};
extern const char *DAT_00BF1AD8;
int FUN_0041E160(unsigned);

#include <stdio.h>
class FeslMessage
{
  public:
    void FUN_00424690(const char *, const char *);
};
class FeslObject
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c(FeslMessage *, int, int, int, int, int, int, int, int);
    void FUN_0042DDC0(FeslMessage *, int, int, int, int, int, int, int, int, int, int, int);
};

// From src/ThirdParty_Fesl/0x0042D230_FUN_0042D230.cpp
// Resets the message and writes owners, period, and rank entries.
// FUNCTION: 0x0042D230
void FeslContext::FUN_0042D230(FeslBuf *msg, Owner *owners, unsigned count, Entry *entries, unsigned n, unsigned period)
{
    const char *txn = DAT_00BF1AD8;
    msg->Reset();
    msg->unk18 = 0x72616e6b;
    msg->FUN_00424690("TXN", txn);
    FUN_0042CE70(msg, owners, count);
    msg->FUN_00424580("periodId", FUN_0041E160(period));
    FUN_004285A0(msg, entries, n);
}

// From src/ThirdParty_Fesl/0x0042DDC0_FUN_0042DDC0.cpp
// Adds UID, R-UID and TYPE fields after forwarding the other arguments.
// FUNCTION: 0x0042DDC0
void Fesl::TheaterService::FUN_0042DDC0(TxnPacket *fields, __int64 userId, unsigned port,
                                              unsigned intPort, int type, void *attrs, __int64 *groups, unsigned count,
                                              int playerType, __int64 groupId)
{
    int buf[8];
    FUN_0042DB70(fields, port, intPort, attrs, groups, count, playerType, groupId);
    sprintf((char *)buf, "%I64d", userId);
    fields->FUN_00424690("UID", (char *)buf);
    sprintf((char *)buf, "%I64d", userId);
    fields->FUN_00424690("R-UID", (char *)buf);
    switch (type)
    {
    case 0:
        fields->FUN_00424690("TYPE", "G");
        break;
    case 1:
        fields->FUN_00424690("TYPE", "P");
        break;
    }
}

const char *DAT_00BF1AD8;
