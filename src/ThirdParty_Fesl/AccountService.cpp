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

char DAT_00c1d9ec;

void *DAT_00bf1004 = (void *)"acct";

void *DAT_00bf14a4 = (void *)"";

const char *DAT_00bf14a8;

int DAT_00bf14ac;

void *DAT_00bf14b0 = (void *)"";

const char *DAT_00bf14b4;

int DAT_00bf14b8;

void *DAT_00bf14bc = (void *)"";

int DAT_00bf14c4;

void *DAT_00bf14c8 = (void *)"";

int DAT_00bf14d0;

void *DAT_00bf14d4 = (void *)"";

int DAT_00bf14dc;

void *DAT_00bf14e0 = (void *)"";

int DAT_00bf14e8;

void *DAT_00bf14ec = (void *)"";

int DAT_00bf14f4;

void *DAT_00bf14f8 = (void *)"";

int DAT_00bf1500;

void *DAT_00bf1504 = (void *)"";

const char *DAT_00bf1508;

int DAT_00bf150c;

void *DAT_00bf1510 = (void *)"";

int DAT_00bf1518;

void *DAT_00bf151c = (void *)"";

int DAT_00bf1524;

void *DAT_00bf1528 = (void *)"";

int DAT_00bf1530;

void *DAT_00bf1534 = (void *)"";

int DAT_00bf153c;

void *DAT_00bf1540 = (void *)"";

int DAT_00bf1548;

void *DAT_00bf154c = (void *)"";

const char *DAT_00bf1550;

int DAT_00bf1554;

void *DAT_00bf1558 = (void *)"";

int DAT_00bf1560;

void *DAT_00bf1564 = (void *)"";

int DAT_00bf156c;

void *DAT_00bf1570 = (void *)"";

const char *DAT_00bf1574;

int DAT_00bf1578;

void *DAT_00bf157c = (void *)"";

int DAT_00bf1584;

void *DAT_00bf1588 = (void *)"";

const char *DAT_00bf158c;

int DAT_00bf1590;

void *DAT_00bf1594 = (void *)"";

const char *DAT_00bf1598;

int DAT_00bf159c;

void *DAT_00bf15a0 = (void *)"";

const char *DAT_00bf15a4;

int DAT_00bf15a8;

void *DAT_00bf15ac = (void *)"";

const char *DAT_00bf15b0;

int DAT_00bf15b4;

void *DAT_00bf15b8 = (void *)"";

int DAT_00bf15c0;

void *DAT_00bf15c4 = (void *)"";

int DAT_00bf15cc;

void *DAT_00bf15d0 = (void *)"";

const char *DAT_00bf15d4;

int DAT_00bf15d8;

void *DAT_00bf15dc = (void *)"";

const char *DAT_00bf15e0;

int DAT_00bf15e4;

void *DAT_00bf15e8 = (void *)"";

int DAT_00bf15f0;

void *DAT_00bf15f4 = (void *)"";

int DAT_00bf15fc;

__forceinline Fesl::AccountService::AccountService(ServiceHubImpl *hub) : FeslUnknown_00421660(hub)
{
    FUN_004216B0();
}

// FUNCTION: 0x00428460
int Fesl::AccountService::vf00()
{
    return reinterpret_cast<int>(GetHub()->unkE0);
}

// FUNCTION: 0x0042A380
void Fesl::AccountService::vf64(TxnPacket *fields)
{
    int storage[4];
    char *name = reinterpret_cast<char *>(storage);
    name[0] = 0;
    vf18(fields, name);
}

// FUNCTION: 0x0042A3A0
void Fesl::AccountService::vf0C(TxnPacket *txn, const char *password, const char *newPassword, char encrypted)
{
    vf7C(txn, password, newPassword, encrypted);
}

// FUNCTION: 0x0042A3C0
void Fesl::AccountService::vf14(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                                const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zip, const char *country, const char *language)
{
    vf88(fields, nuid, password, optin, third, email, dob, first, last, gender, street, street2, city, state, zip,
         country, language);
}

// FUNCTION: 0x0042A3D0
void Fesl::AccountService::vf28(TxnPacket *fields, __int64 *ids, unsigned nids, const char **names, unsigned nnames,
                                __int64 *xuids, unsigned nxuids)
{
    vf8C(fields, ids, nids, names, nnames, xuids, nxuids);
}

// FUNCTION: 0x0042A3F0
Fesl::LegacyCommand *Fesl::AccountService::vf04(TxnPacket *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;

    LegacyCommand **entry = DAT_00BF1008;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<const char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x0042A4A0
void Fesl::AccountService::vf48(TxnPacket *fields, const char *nuid, const char *password, char encrypted,
                                const char *info, const char *tos)
{
    const char *txn = DAT_00bf14a8;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424580("returnEncryptedInfo", encrypted != 0);
    if (info && *info)
    {
        fields->FUN_00424690("encryptedInfo", info);
    }
    else
    {
        fields->FUN_00424690("nuid", nuid);
        fields->FUN_00424690("password", password);
    }
    fields->FUN_00424690("macAddr", GetHub()->macAddress);
    if (tos)
        fields->FUN_00424690("tosVersion", tos);
}

// FUNCTION: 0x0042A550
void Fesl::AccountService::vf50(TxnPacket *fields, const char *nuid, const char *password, bool globalOptin,
                                bool thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                                const char *firstName, const char *lastName, int gender, const char *street,
                                const char *street2, const char *city, const char *state, const char *zipCode,
                                const char *country, const char *language, const char *tosVersion)
{
    const char *txn = DAT_00bf14b4;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("nuid", nuid);
    fields->FUN_00424690("password", password);
    fields->FUN_00424580("globalOptin", globalOptin ? 1 : 0);
    fields->FUN_00424580("thirdPartyOptin", thirdPartyOptin ? 1 : 0);
    if (parentalEmail)
    {
        fields->FUN_00424690("parentalEmail", parentalEmail);
    }
    fields->FUN_00424580("DOBDay", dob->day);
    fields->FUN_00424580("DOBMonth", dob->month);
    fields->FUN_00424580("DOBYear", dob->year);
    if (firstName)
    {
        fields->FUN_00424690("first_Name", firstName);
    }
    if (lastName)
    {
        fields->FUN_00424690("last_Name", lastName);
    }
    if (gender == 3)
    {
        fields->FUN_00424690("gender", "M");
    }
    else if (gender == 2)
    {
        fields->FUN_00424690("gender", "F");
    }
    if (street)
    {
        fields->FUN_00424690("street", street);
    }
    if (street2)
    {
        fields->FUN_00424690("street2", street2);
    }
    if (city)
    {
        fields->FUN_00424690("city", city);
    }
    if (state)
    {
        fields->FUN_00424690("state", state);
    }
    if (zipCode)
    {
        fields->FUN_00424690("zipCode", zipCode);
    }
    if (country)
    {
        fields->FUN_00424690("country", country);
    }
    if (language)
    {
        fields->FUN_00424690("language", language);
    }
    if (tosVersion)
    {
        fields->FUN_00424690("tosVersion", tosVersion);
    }
}

// FUNCTION: 0x0042A710
void Fesl::AccountService::vf54(TxnPacket *fields, char *name)
{
    char *value = DAT_00BF14C0;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690(DAT_00AE31D8, value);
    fields->FUN_00424690(DAT_00AE39B8, name);
}

// FUNCTION: 0x0042A750
void Fesl::AccountService::vf58(TxnPacket *fields, char *param2)
{
    char *p = DAT_00BF14CC;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690(DAT_00AE31D8, p);
    fields->FUN_00424690(DAT_00AE39B8, param2);
}

// FUNCTION: 0x0042A790
void Fesl::AccountService::vf5C(TxnPacket *fields)
{
    char *pcVar1 = DAT_00BF14D8;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", pcVar1);
}

// FUNCTION: 0x0042A7C0
void Fesl::AccountService::vf1C(TxnPacket *fields, char *countryCode)
{
    char *value = DAT_00BF14E4;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", value);
    if (countryCode != 0)
    {
        fields->FUN_00424690("countryCode", countryCode);
    }
}

// FUNCTION: 0x0042A810
void Fesl::AccountService::vf20(TxnPacket *fields, int expires, char **attributes, unsigned count)
{
    int local_30[12];
    char *txn = DAT_00BF14F0;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690(DAT_00AE31D8, txn);
    fields->FUN_00424580(DAT_00AE4350, expires);
    fields->FUN_00424580(DAT_00AE39F8, count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf((char *)local_30, DAT_00AE433C, i);
        fields->FUN_00424690((char *)local_30, attributes[i * 2]);
        sprintf((char *)local_30, DAT_00AE4328, i);
        fields->FUN_00424690((char *)local_30, attributes[i * 2 + 1]);
    }
}

// FUNCTION: 0x0042A8D0
void Fesl::AccountService::vf60(TxnPacket *fields, const char *name, const char **keywords, int count,
                                int maxSuggestions)
{
    int keybuf[8];
    char *key = (char *)keybuf;
    char *txn = DAT_00BF14FC;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("name", name);
    fields->FUN_00424580("maxSuggestions", maxSuggestions);
    for (int i = 0; i < count; i++)
    {
        sprintf(key, "keywords.%d", i);
        fields->FUN_00424690(key, keywords[i]);
    }
    fields->FUN_00424580("keywords.[]", count);
}

// FUNCTION: 0x0042A980
void Fesl::AccountService::vf7C(TxnPacket *fields, const char *password, const char *newPassword, char encrypted)
{
    char *txn = DAT_00BF1514;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("password", password);
    fields->FUN_00424690("newPassword", newPassword);
    fields->FUN_00424580("returnEncryptedInfo", encrypted != 0);
}

// FUNCTION: 0x0042A9F0
void Fesl::AccountService::vf4C(TxnPacket *fields, const char *name)
{
    const char *value = DAT_00bf1508;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", value);
    fields->FUN_00424690("name", name);
}

// FUNCTION: 0x0042AA30
void Fesl::AccountService::vf80(TxnPacket *fields)
{
    char *pcVar1 = DAT_00BF1520;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", pcVar1);
}

// FUNCTION: 0x0042AA60
void Fesl::AccountService::vf84(TxnPacket *fields, char *nuid, char *password)
{
    char *txn = DAT_00BF152C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("nuid", nuid);
    fields->FUN_00424690("password", password);
}

// FUNCTION: 0x0042AAB0
void Fesl::AccountService::vf18(TxnPacket *fields, char *param2)
{
    char *p = DAT_00BF1544;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690(DAT_00AE31D8, p);
    fields->FUN_00424690(DAT_00AE438C, param2);
}

// FUNCTION: 0x0042AAF0
void Fesl::AccountService::vf88(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                                const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zip, const char *country, const char *language)
{
    const char *txn = DAT_00bf1550;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("nuid", nuid);
    fields->FUN_00424690("password", password);
    fields->FUN_00424580("globalOptin", optin != 0);
    fields->FUN_00424580("thirdPartyOptin", third != 0);
    if (email)
        fields->FUN_00424690("parentalEmail", email);
    if (dob)
    {
        fields->FUN_00424580("DOBDay", dob->day);
        fields->FUN_00424580("DOBMonth", dob->month);
        fields->FUN_00424580("DOBYear", dob->year);
    }
    if (first)
        fields->FUN_00424690("first_Name", first);
    if (last)
        fields->FUN_00424690("last_Name", last);
    if (gender == 3)
        fields->FUN_00424690("gender", "M");
    else if (gender == 2)
        fields->FUN_00424690("gender", "F");
    if (street)
        fields->FUN_00424690("street", street);
    if (street2)
        fields->FUN_00424690("street2", street2);
    if (city)
        fields->FUN_00424690("city", city);
    if (state)
        fields->FUN_00424690("state", state);
    if (zip)
        fields->FUN_00424690("zipCode", zip);
    if (country)
        fields->FUN_00424690("country", country);
    if (language)
        fields->FUN_00424690("language", language);
}

// FUNCTION: 0x0042ACA0
void Fesl::AccountService::vf38(TxnPacket *fields)
{
    char *pcVar1 = DAT_00BF155C;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", pcVar1);
}

// FUNCTION: 0x0042ACD0
void Fesl::AccountService::vf68(TxnPacket *fields, const char *unused, const char *tosVersion, const char *macAddr)
{
    char *value = DAT_00BF1568;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", value);
    fields->FUN_00424690("macAddr", macAddr);
    fields->FUN_00424690("consoleId", "012345678");
    if (tosVersion != 0)
        fields->FUN_00424690("tosVersion", tosVersion);
}

// FUNCTION: 0x0042AD40
void Fesl::AccountService::vf6C(TxnPacket *fields, int unused, const char *nuid, const char *password, char globalOptin,
                                char thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                                const char *firstName, const char *lastName, int gender, const char *street,
                                const char *street2, const char *city, const char *state, const char *zipCode,
                                const char *country, const char *language, const char *tosVersion)
{
    const char *txn = DAT_00bf1574;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("nuid", nuid);
    fields->FUN_00424690("password", password);
    fields->FUN_00424580("globalOptin", globalOptin != 0);
    fields->FUN_00424580("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail)
    {
        fields->FUN_00424690("parentalEmail", parentalEmail);
    }
    fields->FUN_00424580("DOBDay", dob->day);
    fields->FUN_00424580("DOBMonth", dob->month);
    fields->FUN_00424580("DOBYear", dob->year);
    if (firstName)
    {
        fields->FUN_00424690("first_Name", firstName);
    }
    if (lastName)
    {
        fields->FUN_00424690("last_Name", lastName);
    }
    if (gender == 3)
    {
        fields->FUN_00424690("gender", "M");
    }
    else if (gender == 2)
    {
        fields->FUN_00424690("gender", "F");
    }
    if (street)
    {
        fields->FUN_00424690("street", street);
    }
    if (street2)
    {
        fields->FUN_00424690("street2", street2);
    }
    if (city)
    {
        fields->FUN_00424690("city", city);
    }
    if (state)
    {
        fields->FUN_00424690("state", state);
    }
    if (zipCode)
    {
        fields->FUN_00424690("zipCode", zipCode);
    }
    if (country)
    {
        fields->FUN_00424690("country", country);
    }
    if (language)
    {
        fields->FUN_00424690("language", language);
    }
    if (tosVersion)
    {
        fields->FUN_00424690("tosVersion", tosVersion);
    }
}

// FUNCTION: 0x0042AF00
void Fesl::AccountService::vf70(TxnPacket *fields, const unsigned char *a, int b, const char *c, const char *d)
{
    char *value = DAT_00BF1580;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", value);
    fields->FUN_004247C0("ticket", a, b);
    fields->FUN_00424690("macAddr", d);
    fields->FUN_00424690("consoleId", "012345678");
    if (c)
        fields->FUN_00424690("tosVersion", c);
}

// FUNCTION: 0x0042AF80
void Fesl::AccountService::vf74(TxnPacket *fields, unsigned char *ticket, int count, const char *nuid,
                                const char *password, char globalOptin, char thirdPartyOptin, const char *parentalEmail,
                                FeslDate *dob, const char *firstName, const char *lastName, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zipCode, const char *country, const char *language, const char *tosVersion)
{
    const char *txn = DAT_00bf158c;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_004247C0("ticket", ticket, count);
    fields->FUN_00424690("nuid", nuid);
    fields->FUN_00424690("password", password);
    fields->FUN_00424580("globalOptin", globalOptin != 0);
    fields->FUN_00424580("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail)
        fields->FUN_00424690("parentalEmail", parentalEmail);
    fields->FUN_00424580("DOBDay", dob->day);
    fields->FUN_00424580("DOBMonth", dob->month);
    fields->FUN_00424580("DOBYear", dob->year);
    if (firstName)
        fields->FUN_00424690("first_Name", firstName);
    if (lastName)
        fields->FUN_00424690("last_Name", lastName);
    if (gender == 3)
        fields->FUN_00424690("gender", "M");
    else if (gender == 2)
        fields->FUN_00424690("gender", "F");
    if (street)
        fields->FUN_00424690("street", street);
    if (street2)
        fields->FUN_00424690("street2", street2);
    if (city)
        fields->FUN_00424690("city", city);
    if (state)
        fields->FUN_00424690("state", state);
    if (zipCode)
        fields->FUN_00424690("zipCode", zipCode);
    if (country)
        fields->FUN_00424690("country", country);
    if (language)
        fields->FUN_00424690("language", language);
    if (tosVersion)
        fields->FUN_00424690("tosVersion", tosVersion);
}

// FUNCTION: 0x0042B160
void Fesl::AccountService::vf78(TxnPacket *fields, const unsigned char *a, int b)
{
    char *value = DAT_00BF1538;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", value);
    fields->FUN_004247C0("ticket", a, b);
}

// FUNCTION: 0x0042B1B0
void Fesl::AccountService::vf30(TxnPacket *fields, const char *name, int searchType, char retrieve, int chunkSize)
{
    const char *txn = DAT_00bf15b0;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("screenName", name);
    fields->FUN_00424580("searchType", searchType);
    fields->FUN_00424580("retrieveUserIds", retrieve != 0);
    if (chunkSize > 0)
        fields->FUN_00424580("chunkSize", chunkSize);
}

// FUNCTION: 0x0042B230
void Fesl::AccountService::vf90(TxnPacket *fields, const char *nuid, const char *password, const char *encrypted,
                                const char *key, const char *product)
{
    const char *txn = DAT_00bf15e0;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("key", key);
    if (product && *product)
        fields->FUN_00424690("productId", product);
    if (encrypted && *encrypted)
    {
        fields->FUN_00424690("encryptedInfo", encrypted);
        return;
    }
    fields->FUN_00424690("nuid", nuid);
    fields->FUN_00424690("password", password);
}

// FUNCTION: 0x0042B2D0
void Fesl::AccountService::vf44(TxnPacket *fields, const char *key, const char *productId)
{
    char *txn = DAT_00BF15EC;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("key", key);
    if (productId && *productId)
    {
        fields->FUN_00424690("productId", productId);
    }
}

// FUNCTION: 0x0042B330
void Fesl::AccountService::vf34(TxnPacket *fields)
{
    char *value = DAT_00BF15BC;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", value);
}

// FUNCTION: 0x0042B360
void Fesl::AccountService::vf2C(TxnPacket *fields)
{
    char *pcVar1 = DAT_00BF15F8;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", pcVar1);
}

// FUNCTION: 0x0042B390
void Fesl::AccountService::vf8C(TxnPacket *fields, __int64 *ids, unsigned nids, const char **names, unsigned nnames,
                                __int64 *xuids, unsigned nxuids)
{
    struct Buffer32
    {
        int data[8];
    } value;
    struct Buffer256
    {
        int data[64];
    } key;
    const char *txn = DAT_00bf15a4;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    if (nids > 0)
    {
        if (nnames > 0 || nxuids > 0)
            goto error;
        fields->FUN_00424580("userInfo.[]", nids);
        for (unsigned i = 0; i < nids; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.userId", i);
            sprintf((char *)&value, "%I64d", ids[i]);
            fields->FUN_00424690((char *)&key, (char *)&value);
        }
    }
    if (nnames > 0)
    {
        if (nids > 0 || nxuids > 0)
            goto error;
        fields->FUN_00424580("userInfo.[]", nnames);
        for (unsigned i = 0; i < nnames; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.userName", i);
            fields->FUN_00424690((char *)&key, names[i]);
        }
    }
    if (nxuids > 0)
    {
        if (nnames > 0 || nids > 0)
            goto error;
        fields->FUN_00424580("userInfo.[]", nxuids);
        for (unsigned i = 0; i < nxuids; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.xuid", i);
            sprintf((char *)&value, "%I64d", xuids[i]);
            fields->FUN_00424690((char *)&key, (char *)&value);
        }
    }
    return;
error:
    fields->SetStatus(0x15);
}

// FUNCTION: 0x0042B560
void Fesl::AccountService::vf24(TxnPacket *fields, unsigned *ids, unsigned count, const char **names,
                                unsigned nameCount)
{
    int valueBuffer[8];
    int keyBuffer[64];
    char *value = (char *)valueBuffer;
    char *key = (char *)keyBuffer;
    const char *txn = DAT_00bf15a4;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", txn);
    if (count > 0)
    {
        if (nameCount > 0)
        {
            fields->SetStatus(0x15);
            return;
        }
        fields->FUN_00424580("userInfo.[]", count);

        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "userInfo.%i.userId", i);
            sprintf(value, "%I64d", *(__int64 *)(ids + i * 4 + 2));
            fields->FUN_00424690(key, value);
            sprintf(key, "userInfo.%i.namespace", i);
            fields->FUN_00424690(key, (const char *)ids[i * 4]);
        }
    }
    if (nameCount > 0)
    {
        if (count > 0)
        {
            fields->SetStatus(0x15);
            return;
        }
        fields->FUN_00424580("userInfo.[]", nameCount);
        for (unsigned i = 0; i < nameCount; ++i)
        {
            sprintf(key, "userInfo.%i.userName", i);
            fields->FUN_00424690(key, names[i * 2 + 1]);
            sprintf(key, "userInfo.%i.namespace", i);
            fields->FUN_00424690(key, names[i * 2]);
        }
    }
}

// Adds entitlement and date fields to the request.
// FUNCTION: 0x0042B6D0
void Fesl::AccountService::FUN_0042B6D0(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                        bool global, const char *status, const char *group, const char *catalog,
                                        const char *product, FeslDate *start, FeslDate *end)
{
    unsigned storage[8];
    char *text = reinterpret_cast<char *>(storage);
    if (id && *id)
        fields->FUN_00424690("entitlementId", id);
    if (tag && *tag)
        fields->FUN_00424690("entitlementTag", tag);
    if (userId)
    {
        if (master)
        {
            sprintf(text, "%I64d", userId);
            fields->FUN_00424690("masterUserId", text);
        }
        else
        {
            sprintf(text, "%I64d", userId);
            fields->FUN_00424690("userId", text);
        }
    }
    fields->FUN_00424580("global", global != 0);
    if (status && *status)
        fields->FUN_00424690("status", status);
    if (group && *group)
        fields->FUN_00424690("groupName", group);
    if (catalog && *catalog)
        fields->FUN_00424690("productCatalog", catalog);
    if (product && *product)
        fields->FUN_00424690("productId", product);
    if (start)
    {
        text[0] = 0;
        start->ToString(text, 25);
        fields->FUN_00424690("grantStartDate", text);
    }
    if (end)
    {
        text[0] = 0;
        end->ToString(text, 25);
        fields->FUN_00424690("grantEndDate", text);
    }
}

// Creates the account service for the shared hub.
// FUNCTION: 0x0042B8B0
Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AccountService), 0)
                                : malloc(sizeof(Fesl::AccountService));
    return memory ? new (memory) Fesl::AccountService(hub) : 0;
}

const char DAT_00AE39B8[] = "name";

const char DAT_00AE39F8[] = "attributes.[]";

const char DAT_00AE4328[] = "attributes.%u.value";

const char DAT_00AE433C[] = "attributes.%u.name";

const char DAT_00AE4350[] = "expires";

const char DAT_00AE438C[] = "namespace";

// FUNCTION: 0x0042E8D0
void Fesl::AccountService::vf3C(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                bool global, const char *status, const char *group, const char *catalog,
                                const char *product, FeslDate *start, FeslDate *end)
{
    const char *transaction = DAT_00BF15C8;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", transaction);
    FUN_0042B6D0(fields, userId, master, id, tag, global, status, group, catalog, product, start, end);
}

// FUNCTION: 0x0042E950
void Fesl::AccountService::vf40(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                bool global, const char *status, const char *group, const char *catalog,
                                const char *product, FeslDate *start, FeslDate *end)
{
    const char *transaction = DAT_00bf15d4;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x61636374);
    fields->FUN_00424690("TXN", transaction);
    FUN_0042B6D0(fields, userId, master, id, tag, global, status, group, catalog, product, start, end);
}
