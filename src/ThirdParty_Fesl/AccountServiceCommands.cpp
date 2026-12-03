// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AccountService.h"

extern char DAT_00c1d9ec;

extern void *DAT_00bf1004;

extern void *DAT_00bf14a4;

extern const char *DAT_00bf14a8;

extern int DAT_00bf14ac;

extern void *DAT_00bf14b0;

extern const char *DAT_00bf14b4;

extern int DAT_00bf14b8;

extern void *DAT_00bf14bc;

extern const char *DAT_00bf14c0;

extern int DAT_00bf14c4;

extern void *DAT_00bf14c8;

extern const char *DAT_00bf14cc;

extern int DAT_00bf14d0;

extern void *DAT_00bf14d4;

extern const char *DAT_00bf14d8;

extern int DAT_00bf14dc;

extern void *DAT_00bf14e0;

extern const char *DAT_00bf14e4;

extern int DAT_00bf14e8;

extern void *DAT_00bf14ec;

extern const char *DAT_00bf14f0;

extern int DAT_00bf14f4;

extern void *DAT_00bf14f8;

extern const char *DAT_00bf14fc;

extern int DAT_00bf1500;

extern void *DAT_00bf1504;

extern const char *DAT_00bf1508;

extern int DAT_00bf150c;

extern void *DAT_00bf1510;

extern const char *DAT_00bf1514;

extern int DAT_00bf1518;

extern void *DAT_00bf151c;

extern const char *DAT_00bf1520;

extern int DAT_00bf1524;

extern void *DAT_00bf1528;

extern const char *DAT_00bf152c;

extern int DAT_00bf1530;

extern void *DAT_00bf1534;

extern const char *DAT_00bf1538;

extern int DAT_00bf153c;

extern void *DAT_00bf1540;

extern const char *DAT_00bf1544;

extern int DAT_00bf1548;

extern void *DAT_00bf154c;

extern const char *DAT_00bf1550;

extern int DAT_00bf1554;

extern void *DAT_00bf1558;

extern const char *DAT_00bf155c;

extern int DAT_00bf1560;

extern void *DAT_00bf1564;

extern const char *DAT_00bf1568;

extern int DAT_00bf156c;

extern void *DAT_00bf1570;

extern const char *DAT_00bf1574;

extern int DAT_00bf1578;

extern void *DAT_00bf157c;

extern const char *DAT_00bf1580;

extern int DAT_00bf1584;

extern void *DAT_00bf1588;

extern const char *DAT_00bf158c;

extern int DAT_00bf1590;

extern void *DAT_00bf1594;

extern const char *DAT_00bf1598;

extern int DAT_00bf159c;

extern void *DAT_00bf15a0;

extern const char *DAT_00bf15a4;

extern int DAT_00bf15a8;

extern void *DAT_00bf15ac;

extern const char *DAT_00bf15b0;

extern int DAT_00bf15b4;

extern void *DAT_00bf15b8;

extern const char *DAT_00bf15bc;

extern int DAT_00bf15c0;

extern void *DAT_00bf15c4;

extern const char *DAT_00bf15c8;

extern int DAT_00bf15cc;

extern void *DAT_00bf15d0;

extern const char *DAT_00bf15d4;

extern int DAT_00bf15d8;

extern void *DAT_00bf15dc;

extern const char *DAT_00bf15e0;

extern int DAT_00bf15e4;

extern void *DAT_00bf15e8;

extern const char *DAT_00bf15ec;

extern int DAT_00bf15f0;

extern void *DAT_00bf15f4;

extern const char *DAT_00bf15f8;

extern int DAT_00bf15fc;

#include "Fesl/TxnPacket.h"
#include "Fesl/FeslDate.h"
#include "ServiceHubImpl.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include <new>

extern Fesl::LegacyCommand *DAT_00BF1008[];

extern char *DAT_00BF14C0;

extern const char *DAT_00BF15C8;

extern char *DAT_00BF14CC;

extern char *DAT_00BF14D8;

extern char *DAT_00BF14E4;

extern char *DAT_00BF14F0;

extern char *DAT_00BF14FC;

extern char *DAT_00BF1514;

extern char *DAT_00BF1520;

extern char *DAT_00BF152C;

extern char *DAT_00BF1538;

extern char *DAT_00BF1544;

extern char *DAT_00BF155C;

extern char *DAT_00BF1568;

extern char *DAT_00BF1580;

extern char *DAT_00BF15BC;

extern char *DAT_00BF15EC;

extern char *DAT_00BF15F8;

extern const char DAT_00AE31D8[];

extern const char DAT_00AE39B8[];

extern const char DAT_00AE39F8[];

extern const char DAT_00AE4328[];

extern const char DAT_00AE433C[];

extern const char DAT_00AE4350[];

extern const char DAT_00AE438C[];

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, int *buffer)
{
    unsigned char *txn = fields->FUN_0041FC40("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x004216B0
void Fesl::AccountService::FUN_004216B0()
{
    if (!DAT_00c1d9ec)
    {
        DAT_00bf14a4 = DAT_00bf1004;
        DAT_00bf14a8 = "NuLogin";
        DAT_00bf14ac = 0;
        DAT_00bf14b0 = DAT_00bf1004;
        DAT_00bf14b4 = "NuAddAccount";
        DAT_00bf14b8 = 0;
        DAT_00bf14bc = DAT_00bf1004;
        DAT_00bf14c0 = "NuAddPersona";
        DAT_00bf14c4 = 0;
        DAT_00bf14c8 = DAT_00bf1004;
        DAT_00bf14cc = "NuDisablePersona";
        DAT_00bf14d0 = 0;
        DAT_00bf14d4 = DAT_00bf1004;
        DAT_00bf14d8 = "GetCountryList";
        DAT_00bf14dc = 0;
        DAT_00bf14e0 = DAT_00bf1004;
        DAT_00bf14e4 = "NuGetTos";
        DAT_00bf14e8 = 0;
        DAT_00bf14ec = DAT_00bf1004;
        DAT_00bf14f0 = "NuCreateEncryptedToken";
        DAT_00bf14f4 = 0;
        DAT_00bf14f8 = DAT_00bf1004;
        DAT_00bf14fc = "NuSuggestPersonas";
        DAT_00bf1500 = 0;
        DAT_00bf1504 = DAT_00bf1004;
        DAT_00bf1508 = "NuLoginPersona";
        DAT_00bf150c = 0;
        DAT_00bf1510 = DAT_00bf1004;
        DAT_00bf1514 = "NuUpdatePassword";
        DAT_00bf1518 = 0;
        DAT_00bf151c = DAT_00bf1004;
        DAT_00bf1520 = "NuGetAccount";
        DAT_00bf1524 = 0;
        DAT_00bf1528 = DAT_00bf1004;
        DAT_00bf152c = "NuGetAccountByNuid";
        DAT_00bf1530 = 0;
        DAT_00bf1534 = DAT_00bf1004;
        DAT_00bf1538 = "NuGetAccountByPS3Ticket";
        DAT_00bf153c = 0;
        DAT_00bf1540 = DAT_00bf1004;
        DAT_00bf1544 = "NuGetPersonas";
        DAT_00bf1548 = 0;
        DAT_00bf154c = DAT_00bf1004;
        DAT_00bf1550 = "NuUpdateAccount";
        DAT_00bf1554 = 0;
        DAT_00bf1558 = DAT_00bf1004;
        DAT_00bf155c = "GameSpyPreAuth";
        DAT_00bf1560 = 0;
        DAT_00bf1564 = DAT_00bf1004;
        DAT_00bf1568 = "NuXBL360Login";
        DAT_00bf156c = 0;
        DAT_00bf1570 = DAT_00bf1004;
        DAT_00bf1574 = "NuXBL360AddAccount";
        DAT_00bf1578 = 0;
        DAT_00bf157c = DAT_00bf1004;
        DAT_00bf1580 = "NuPS3Login";
        DAT_00bf1584 = 0;
        DAT_00bf1588 = DAT_00bf1004;
        DAT_00bf158c = "NuPS3AddAccount";
        DAT_00bf1590 = 0;
        DAT_00bf1594 = DAT_00bf1004;
        DAT_00bf1598 = "TransactionException";
        DAT_00bf159c = 0;
        DAT_00bf15a0 = DAT_00bf1004;
        DAT_00bf15a4 = "NuLookupUserInfo";
        DAT_00bf15a8 = 0;
        DAT_00bf15ac = DAT_00bf1004;
        DAT_00bf15b0 = "NuSearchOwners";
        DAT_00bf15b4 = 0;
        DAT_00bf15b8 = DAT_00bf1004;
        DAT_00bf15bc = "GetTelemetryToken";
        DAT_00bf15c0 = 0;
        DAT_00bf15c4 = DAT_00bf1004;
        DAT_00bf15c8 = "NuGetEntitlements";
        DAT_00bf15cc = 0;
        DAT_00bf15d0 = DAT_00bf1004;
        DAT_00bf15d4 = "NuGetEntitlementCount";
        DAT_00bf15d8 = 0;
        DAT_00bf15dc = DAT_00bf1004;
        DAT_00bf15e0 = "NuEntitleGame";
        DAT_00bf15e4 = 0;
        DAT_00bf15e8 = DAT_00bf1004;
        DAT_00bf15ec = "NuEntitleUser";
        DAT_00bf15f0 = 0;
        DAT_00bf15f4 = DAT_00bf1004;
        DAT_00bf15f8 = "GetLockerURL";
        DAT_00bf15fc = 0;
        DAT_00c1d9ec = 1;
    }
}

extern char DAT_00c1d9ec;

extern void *DAT_00bf1004;

extern void *DAT_00bf14a4;

extern const char *DAT_00bf14a8;

extern int DAT_00bf14ac;

extern void *DAT_00bf14b0;

extern const char *DAT_00bf14b4;

extern int DAT_00bf14b8;

extern void *DAT_00bf14bc;

extern int DAT_00bf14c4;

extern void *DAT_00bf14c8;

extern int DAT_00bf14d0;

extern void *DAT_00bf14d4;

extern int DAT_00bf14dc;

extern void *DAT_00bf14e0;

extern int DAT_00bf14e8;

extern void *DAT_00bf14ec;

extern int DAT_00bf14f4;

extern void *DAT_00bf14f8;

extern int DAT_00bf1500;

extern void *DAT_00bf1504;

extern const char *DAT_00bf1508;

extern int DAT_00bf150c;

extern void *DAT_00bf1510;

extern int DAT_00bf1518;

extern void *DAT_00bf151c;

extern int DAT_00bf1524;

extern void *DAT_00bf1528;

extern int DAT_00bf1530;

extern void *DAT_00bf1534;

extern int DAT_00bf153c;

extern void *DAT_00bf1540;

extern int DAT_00bf1548;

extern void *DAT_00bf154c;

extern const char *DAT_00bf1550;

extern int DAT_00bf1554;

extern void *DAT_00bf1558;

extern int DAT_00bf1560;

extern void *DAT_00bf1564;

extern int DAT_00bf156c;

extern void *DAT_00bf1570;

extern const char *DAT_00bf1574;

extern int DAT_00bf1578;

extern void *DAT_00bf157c;

extern int DAT_00bf1584;

extern void *DAT_00bf1588;

extern const char *DAT_00bf158c;

extern int DAT_00bf1590;

extern void *DAT_00bf1594;

extern const char *DAT_00bf1598;

extern int DAT_00bf159c;

extern void *DAT_00bf15a0;

extern const char *DAT_00bf15a4;

extern int DAT_00bf15a8;

extern void *DAT_00bf15ac;

extern const char *DAT_00bf15b0;

extern int DAT_00bf15b4;

extern void *DAT_00bf15b8;

extern int DAT_00bf15c0;

extern void *DAT_00bf15c4;

extern int DAT_00bf15cc;

extern void *DAT_00bf15d0;

extern const char *DAT_00bf15d4;

extern int DAT_00bf15d8;

extern void *DAT_00bf15dc;

extern const char *DAT_00bf15e0;

extern int DAT_00bf15e4;

extern void *DAT_00bf15e8;

extern int DAT_00bf15f0;

extern void *DAT_00bf15f4;

extern int DAT_00bf15fc;

__forceinline Fesl::AccountService::AccountService(ServiceHubImpl *hub) : FeslUnknown_00421660(hub)
{
    FUN_004216B0();
}
