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
    void SetString(const char *, const char *);
    void SetNumber(const char *, unsigned);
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

// From src/ThirdParty_Fesl/0x0042D230_FUN_0042D230.cpp
// Resets the message and writes owners, period, and rank entries.
// FUNCTION: 0x0042D230
void FeslContext::FUN_0042D230(FeslBuf *msg, Owner *owners, unsigned count, Entry *entries, unsigned n, unsigned period)
{
    const char *txn = DAT_00BF1AD8;
    msg->Reset();
    msg->unk18 = 0x72616e6b;
    msg->SetString("TXN", txn);
    FUN_0042CE70(msg, owners, count);
    msg->SetNumber("periodId", FUN_0041E160(period));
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
    fields->SetString("UID", (char *)buf);
    sprintf((char *)buf, "%I64d", userId);
    fields->SetString("R-UID", (char *)buf);
    switch (type)
    {
    case 0:
        fields->SetString("TYPE", "G");
        break;
    case 1:
        fields->SetString("TYPE", "P");
        break;
    }
}

const char *DAT_00BF1AD8;
