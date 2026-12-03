// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AccountService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslDate.h"
#include "ServiceHubImpl.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include <new>

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, int *buffer)
{
    unsigned char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

namespace Fesl
{
char g_acctCommandsInitialized;
const char *g_acctDomain = "acct";
LegacyCommand g_acctCmdNuLogin = {"", 0, 0};
LegacyCommand g_acctCmdNuAddAccount = {"", 0, 0};
LegacyCommand g_acctCmdNuAddPersona = {"", 0, 0};
LegacyCommand g_acctCmdNuDisablePersona = {"", 0, 0};
LegacyCommand g_acctCmdGetCountryList = {"", 0, 0};
LegacyCommand g_acctCmdNuGetTos = {"", 0, 0};
LegacyCommand g_acctCmdNuCreateEncryptedToken = {"", 0, 0};
LegacyCommand g_acctCmdNuSuggestPersonas = {"", 0, 0};
LegacyCommand g_acctCmdNuLoginPersona = {"", 0, 0};
LegacyCommand g_acctCmdNuUpdatePassword = {"", 0, 0};
LegacyCommand g_acctCmdNuGetAccount = {"", 0, 0};
LegacyCommand g_acctCmdNuGetAccountByNuid = {"", 0, 0};
LegacyCommand g_acctCmdNuGetAccountByPS3Ticket = {"", 0, 0};
LegacyCommand g_acctCmdNuGetPersonas = {"", 0, 0};
LegacyCommand g_acctCmdNuUpdateAccount = {"", 0, 0};
LegacyCommand g_acctCmdGameSpyPreAuth = {"", 0, 0};
LegacyCommand g_acctCmdNuXBL360Login = {"", 0, 0};
LegacyCommand g_acctCmdNuXBL360AddAccount = {"", 0, 0};
LegacyCommand g_acctCmdNuPS3Login = {"", 0, 0};
LegacyCommand g_acctCmdNuPS3AddAccount = {"", 0, 0};
LegacyCommand g_acctCmdTransactionException = {"", 0, 0};
LegacyCommand g_acctCmdNuLookupUserInfo = {"", 0, 0};
LegacyCommand g_acctCmdNuSearchOwners = {"", 0, 0};
LegacyCommand g_acctCmdGetTelemetryToken = {"", 0, 0};
LegacyCommand g_acctCmdNuGetEntitlements = {"", 0, 0};
LegacyCommand g_acctCmdNuGetEntitlementCount = {"", 0, 0};
LegacyCommand g_acctCmdNuEntitleGame = {"", 0, 0};
LegacyCommand g_acctCmdNuEntitleUser = {"", 0, 0};
LegacyCommand g_acctCmdGetLockerURL = {"", 0, 0};
LegacyCommand *g_acctCommandTable[] = {
    &g_acctCmdNuLogin,
    &g_acctCmdNuAddAccount,
    &g_acctCmdNuAddPersona,
    &g_acctCmdNuDisablePersona,
    &g_acctCmdGetCountryList,
    &g_acctCmdNuGetTos,
    &g_acctCmdNuCreateEncryptedToken,
    &g_acctCmdNuSuggestPersonas,
    &g_acctCmdNuLoginPersona,
    &g_acctCmdNuUpdatePassword,
    &g_acctCmdNuGetAccount,
    &g_acctCmdNuGetAccountByNuid,
    &g_acctCmdNuGetAccountByPS3Ticket,
    &g_acctCmdNuGetPersonas,
    &g_acctCmdNuUpdateAccount,
    &g_acctCmdGameSpyPreAuth,
    &g_acctCmdNuXBL360Login,
    &g_acctCmdNuXBL360AddAccount,
    &g_acctCmdNuPS3Login,
    &g_acctCmdNuPS3AddAccount,
    &g_acctCmdTransactionException,
    &g_acctCmdNuLookupUserInfo,
    &g_acctCmdNuSearchOwners,
    &g_acctCmdGetTelemetryToken,
    &g_acctCmdNuGetEntitlements,
    &g_acctCmdNuGetEntitlementCount,
    &g_acctCmdNuEntitleGame,
    &g_acctCmdNuEntitleUser,
    &g_acctCmdGetLockerURL,
    0,
};
} // namespace Fesl

__forceinline Fesl::AccountService::AccountService(ServiceHubImpl *hub) : HubService(hub)
{
    FUN_004216B0();
}

// FUNCTION: 0x00428460
int Fesl::AccountService::vf00()
{
    return reinterpret_cast<int>(GetHub()->feslTransactor);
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

// FUNCTION: 0x0042A3B0
void Fesl::AccountService::vf10(TxnPacket *fields)
{
    vf80(fields);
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

    LegacyCommand **entry = g_acctCommandTable;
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
    const char *txn = g_acctCmdNuLogin.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetNumber("returnEncryptedInfo", encrypted != 0);
    if (info && *info)
    {
        fields->SetString("encryptedInfo", info);
    }
    else
    {
        fields->SetString("nuid", nuid);
        fields->SetString("password", password);
    }
    fields->SetString("macAddr", GetHub()->macAddress);
    if (tos)
        fields->SetString("tosVersion", tos);
}

// FUNCTION: 0x0042A550
void Fesl::AccountService::vf50(TxnPacket *fields, const char *nuid, const char *password, bool globalOptin,
                                bool thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                                const char *firstName, const char *lastName, int gender, const char *street,
                                const char *street2, const char *city, const char *state, const char *zipCode,
                                const char *country, const char *language, const char *tosVersion)
{
    const char *txn = g_acctCmdNuAddAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", globalOptin ? 1 : 0);
    fields->SetNumber("thirdPartyOptin", thirdPartyOptin ? 1 : 0);
    if (parentalEmail)
    {
        fields->SetString("parentalEmail", parentalEmail);
    }
    fields->SetNumber("DOBDay", dob->day);
    fields->SetNumber("DOBMonth", dob->month);
    fields->SetNumber("DOBYear", dob->year);
    if (firstName)
    {
        fields->SetString("first_Name", firstName);
    }
    if (lastName)
    {
        fields->SetString("last_Name", lastName);
    }
    if (gender == 3)
    {
        fields->SetString("gender", "M");
    }
    else if (gender == 2)
    {
        fields->SetString("gender", "F");
    }
    if (street)
    {
        fields->SetString("street", street);
    }
    if (street2)
    {
        fields->SetString("street2", street2);
    }
    if (city)
    {
        fields->SetString("city", city);
    }
    if (state)
    {
        fields->SetString("state", state);
    }
    if (zipCode)
    {
        fields->SetString("zipCode", zipCode);
    }
    if (country)
    {
        fields->SetString("country", country);
    }
    if (language)
    {
        fields->SetString("language", language);
    }
    if (tosVersion)
    {
        fields->SetString("tosVersion", tosVersion);
    }
}

// FUNCTION: 0x0042A710
void Fesl::AccountService::vf54(TxnPacket *fields, char *name)
{
    char *value = const_cast<char *>(g_acctCmdNuAddPersona.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetString("name", name);
}

// FUNCTION: 0x0042A750
void Fesl::AccountService::vf58(TxnPacket *fields, char *param2)
{
    char *p = const_cast<char *>(g_acctCmdNuDisablePersona.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", p);
    fields->SetString("name", param2);
}

// FUNCTION: 0x0042A790
void Fesl::AccountService::vf5C(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdGetCountryList.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042A7C0
void Fesl::AccountService::vf1C(TxnPacket *fields, char *countryCode)
{
    char *value = const_cast<char *>(g_acctCmdNuGetTos.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    if (countryCode != 0)
    {
        fields->SetString("countryCode", countryCode);
    }
}

// FUNCTION: 0x0042A810
void Fesl::AccountService::vf20(TxnPacket *fields, int expires, char **attributes, unsigned count)
{
    int local_30[12];
    char *txn = const_cast<char *>(g_acctCmdNuCreateEncryptedToken.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetNumber("expires", expires);
    fields->SetNumber("attributes.[]", count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf((char *)local_30, "attributes.%u.name", i);
        fields->SetString((char *)local_30, attributes[i * 2]);
        sprintf((char *)local_30, "attributes.%u.value", i);
        fields->SetString((char *)local_30, attributes[i * 2 + 1]);
    }
}

// FUNCTION: 0x0042A8D0
void Fesl::AccountService::vf60(TxnPacket *fields, const char *name, const char **keywords, int count,
                                int maxSuggestions)
{
    int keybuf[8];
    char *key = (char *)keybuf;
    char *txn = const_cast<char *>(g_acctCmdNuSuggestPersonas.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("name", name);
    fields->SetNumber("maxSuggestions", maxSuggestions);
    for (int i = 0; i < count; i++)
    {
        sprintf(key, "keywords.%d", i);
        fields->SetString(key, keywords[i]);
    }
    fields->SetNumber("keywords.[]", count);
}

// FUNCTION: 0x0042A980
void Fesl::AccountService::vf7C(TxnPacket *fields, const char *password, const char *newPassword, char encrypted)
{
    char *txn = const_cast<char *>(g_acctCmdNuUpdatePassword.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("password", password);
    fields->SetString("newPassword", newPassword);
    fields->SetNumber("returnEncryptedInfo", encrypted != 0);
}

// FUNCTION: 0x0042A9F0
void Fesl::AccountService::vf4C(TxnPacket *fields, const char *name)
{
    const char *value = g_acctCmdNuLoginPersona.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetString("name", name);
}

// FUNCTION: 0x0042AA30
void Fesl::AccountService::vf80(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdNuGetAccount.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042AA60
void Fesl::AccountService::vf84(TxnPacket *fields, char *nuid, char *password)
{
    char *txn = const_cast<char *>(g_acctCmdNuGetAccountByNuid.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
}

// FUNCTION: 0x0042AAB0
void Fesl::AccountService::vf18(TxnPacket *fields, char *param2)
{
    char *p = const_cast<char *>(g_acctCmdNuGetPersonas.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", p);
    fields->SetString("namespace", param2);
}

// FUNCTION: 0x0042AAF0
void Fesl::AccountService::vf88(TxnPacket *fields, const char *nuid, const char *password, char optin, char third,
                                const char *email, FeslDate *dob, const char *first, const char *last, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zip, const char *country, const char *language)
{
    const char *txn = g_acctCmdNuUpdateAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", optin != 0);
    fields->SetNumber("thirdPartyOptin", third != 0);
    if (email)
        fields->SetString("parentalEmail", email);
    if (dob)
    {
        fields->SetNumber("DOBDay", dob->day);
        fields->SetNumber("DOBMonth", dob->month);
        fields->SetNumber("DOBYear", dob->year);
    }
    if (first)
        fields->SetString("first_Name", first);
    if (last)
        fields->SetString("last_Name", last);
    if (gender == 3)
        fields->SetString("gender", "M");
    else if (gender == 2)
        fields->SetString("gender", "F");
    if (street)
        fields->SetString("street", street);
    if (street2)
        fields->SetString("street2", street2);
    if (city)
        fields->SetString("city", city);
    if (state)
        fields->SetString("state", state);
    if (zip)
        fields->SetString("zipCode", zip);
    if (country)
        fields->SetString("country", country);
    if (language)
        fields->SetString("language", language);
}

// FUNCTION: 0x0042ACA0
void Fesl::AccountService::vf38(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdGameSpyPreAuth.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
}

// FUNCTION: 0x0042ACD0
void Fesl::AccountService::vf68(TxnPacket *fields, const char *unused, const char *tosVersion, const char *macAddr)
{
    char *value = const_cast<char *>(g_acctCmdNuXBL360Login.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetString("macAddr", macAddr);
    fields->SetString("consoleId", "012345678");
    if (tosVersion != 0)
        fields->SetString("tosVersion", tosVersion);
}

// FUNCTION: 0x0042AD40
void Fesl::AccountService::vf6C(TxnPacket *fields, int unused, const char *nuid, const char *password, char globalOptin,
                                char thirdPartyOptin, const char *parentalEmail, const FeslDate *dob,
                                const char *firstName, const char *lastName, int gender, const char *street,
                                const char *street2, const char *city, const char *state, const char *zipCode,
                                const char *country, const char *language, const char *tosVersion)
{
    const char *txn = g_acctCmdNuXBL360AddAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", globalOptin != 0);
    fields->SetNumber("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail)
    {
        fields->SetString("parentalEmail", parentalEmail);
    }
    fields->SetNumber("DOBDay", dob->day);
    fields->SetNumber("DOBMonth", dob->month);
    fields->SetNumber("DOBYear", dob->year);
    if (firstName)
    {
        fields->SetString("first_Name", firstName);
    }
    if (lastName)
    {
        fields->SetString("last_Name", lastName);
    }
    if (gender == 3)
    {
        fields->SetString("gender", "M");
    }
    else if (gender == 2)
    {
        fields->SetString("gender", "F");
    }
    if (street)
    {
        fields->SetString("street", street);
    }
    if (street2)
    {
        fields->SetString("street2", street2);
    }
    if (city)
    {
        fields->SetString("city", city);
    }
    if (state)
    {
        fields->SetString("state", state);
    }
    if (zipCode)
    {
        fields->SetString("zipCode", zipCode);
    }
    if (country)
    {
        fields->SetString("country", country);
    }
    if (language)
    {
        fields->SetString("language", language);
    }
    if (tosVersion)
    {
        fields->SetString("tosVersion", tosVersion);
    }
}

// FUNCTION: 0x0042AF00
void Fesl::AccountService::vf70(TxnPacket *fields, const unsigned char *a, int b, const char *c, const char *d)
{
    char *value = const_cast<char *>(g_acctCmdNuPS3Login.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetBinary("ticket", a, b);
    fields->SetString("macAddr", d);
    fields->SetString("consoleId", "012345678");
    if (c)
        fields->SetString("tosVersion", c);
}

// FUNCTION: 0x0042AF80
void Fesl::AccountService::vf74(TxnPacket *fields, unsigned char *ticket, int count, const char *nuid,
                                const char *password, char globalOptin, char thirdPartyOptin, const char *parentalEmail,
                                FeslDate *dob, const char *firstName, const char *lastName, int gender,
                                const char *street, const char *street2, const char *city, const char *state,
                                const char *zipCode, const char *country, const char *language, const char *tosVersion)
{
    const char *txn = g_acctCmdNuPS3AddAccount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetBinary("ticket", ticket, count);
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
    fields->SetNumber("globalOptin", globalOptin != 0);
    fields->SetNumber("thirdPartyOptin", thirdPartyOptin != 0);
    if (parentalEmail)
        fields->SetString("parentalEmail", parentalEmail);
    fields->SetNumber("DOBDay", dob->day);
    fields->SetNumber("DOBMonth", dob->month);
    fields->SetNumber("DOBYear", dob->year);
    if (firstName)
        fields->SetString("first_Name", firstName);
    if (lastName)
        fields->SetString("last_Name", lastName);
    if (gender == 3)
        fields->SetString("gender", "M");
    else if (gender == 2)
        fields->SetString("gender", "F");
    if (street)
        fields->SetString("street", street);
    if (street2)
        fields->SetString("street2", street2);
    if (city)
        fields->SetString("city", city);
    if (state)
        fields->SetString("state", state);
    if (zipCode)
        fields->SetString("zipCode", zipCode);
    if (country)
        fields->SetString("country", country);
    if (language)
        fields->SetString("language", language);
    if (tosVersion)
        fields->SetString("tosVersion", tosVersion);
}

// FUNCTION: 0x0042B160
void Fesl::AccountService::vf78(TxnPacket *fields, const unsigned char *a, int b)
{
    char *value = const_cast<char *>(g_acctCmdNuGetAccountByPS3Ticket.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
    fields->SetBinary("ticket", a, b);
}

// FUNCTION: 0x0042B1B0
void Fesl::AccountService::vf30(TxnPacket *fields, const char *name, int searchType, char retrieve, int chunkSize)
{
    const char *txn = g_acctCmdNuSearchOwners.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("screenName", name);
    fields->SetNumber("searchType", searchType);
    fields->SetNumber("retrieveUserIds", retrieve != 0);
    if (chunkSize > 0)
        fields->SetNumber("chunkSize", chunkSize);
}

// FUNCTION: 0x0042B230
void Fesl::AccountService::vf90(TxnPacket *fields, const char *nuid, const char *password, const char *encrypted,
                                const char *key, const char *product)
{
    const char *txn = g_acctCmdNuEntitleGame.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("key", key);
    if (product && *product)
        fields->SetString("productId", product);
    if (encrypted && *encrypted)
    {
        fields->SetString("encryptedInfo", encrypted);
        return;
    }
    fields->SetString("nuid", nuid);
    fields->SetString("password", password);
}

// FUNCTION: 0x0042B2D0
void Fesl::AccountService::vf44(TxnPacket *fields, const char *key, const char *productId)
{
    char *txn = const_cast<char *>(g_acctCmdNuEntitleUser.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    fields->SetString("key", key);
    if (productId && *productId)
    {
        fields->SetString("productId", productId);
    }
}

// FUNCTION: 0x0042B330
void Fesl::AccountService::vf34(TxnPacket *fields)
{
    char *value = const_cast<char *>(g_acctCmdGetTelemetryToken.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", value);
}

// FUNCTION: 0x0042B360
void Fesl::AccountService::vf2C(TxnPacket *fields)
{
    char *pcVar1 = const_cast<char *>(g_acctCmdGetLockerURL.name);
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", pcVar1);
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
    const char *txn = g_acctCmdNuLookupUserInfo.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    if (nids > 0)
    {
        if (nnames > 0 || nxuids > 0)
            goto error;
        fields->SetNumber("userInfo.[]", nids);
        for (unsigned i = 0; i < nids; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.userId", i);
            sprintf((char *)&value, "%I64d", ids[i]);
            fields->SetString((char *)&key, (char *)&value);
        }
    }
    if (nnames > 0)
    {
        if (nids > 0 || nxuids > 0)
            goto error;
        fields->SetNumber("userInfo.[]", nnames);
        for (unsigned i = 0; i < nnames; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.userName", i);
            fields->SetString((char *)&key, names[i]);
        }
    }
    if (nxuids > 0)
    {
        if (nnames > 0 || nids > 0)
            goto error;
        fields->SetNumber("userInfo.[]", nxuids);
        for (unsigned i = 0; i < nxuids; ++i)
        {
            sprintf((char *)&key, "userInfo.%i.xuid", i);
            sprintf((char *)&value, "%I64d", xuids[i]);
            fields->SetString((char *)&key, (char *)&value);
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
    const char *txn = g_acctCmdNuLookupUserInfo.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", txn);
    if (count > 0)
    {
        if (nameCount > 0)
        {
            fields->SetStatus(0x15);
            return;
        }
        fields->SetNumber("userInfo.[]", count);

        for (unsigned i = 0; i < count; ++i)
        {
            sprintf(key, "userInfo.%i.userId", i);
            sprintf(value, "%I64d", *(__int64 *)(ids + i * 4 + 2));
            fields->SetString(key, value);
            sprintf(key, "userInfo.%i.namespace", i);
            fields->SetString(key, (const char *)ids[i * 4]);
        }
    }
    if (nameCount > 0)
    {
        if (count > 0)
        {
            fields->SetStatus(0x15);
            return;
        }
        fields->SetNumber("userInfo.[]", nameCount);
        for (unsigned i = 0; i < nameCount; ++i)
        {
            sprintf(key, "userInfo.%i.userName", i);
            fields->SetString(key, names[i * 2 + 1]);
            sprintf(key, "userInfo.%i.namespace", i);
            fields->SetString(key, names[i * 2]);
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
        fields->SetString("entitlementId", id);
    if (tag && *tag)
        fields->SetString("entitlementTag", tag);
    if (userId)
    {
        if (master)
        {
            sprintf(text, "%I64d", userId);
            fields->SetString("masterUserId", text);
        }
        else
        {
            sprintf(text, "%I64d", userId);
            fields->SetString("userId", text);
        }
    }
    fields->SetNumber("global", global != 0);
    if (status && *status)
        fields->SetString("status", status);
    if (group && *group)
        fields->SetString("groupName", group);
    if (catalog && *catalog)
        fields->SetString("productCatalog", catalog);
    if (product && *product)
        fields->SetString("productId", product);
    if (start)
    {
        text[0] = 0;
        start->ToString(text, 25);
        fields->SetString("grantStartDate", text);
    }
    if (end)
    {
        text[0] = 0;
        end->ToString(text, 25);
        fields->SetString("grantEndDate", text);
    }
}

// Creates the account service for the shared hub.
// FUNCTION: 0x0042B840 Fesl::AccountService::`scalar deleting destructor'

// FUNCTION: 0x0042B8B0
Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AccountService), 0)
                                : malloc(sizeof(Fesl::AccountService));
    return memory ? new (memory) Fesl::AccountService(hub) : 0;
}

// FUNCTION: 0x0042E8D0
void Fesl::AccountService::vf3C(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                bool global, const char *status, const char *group, const char *catalog,
                                const char *product, FeslDate *start, FeslDate *end)
{
    const char *transaction = g_acctCmdNuGetEntitlements.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", transaction);
    FUN_0042B6D0(fields, userId, master, id, tag, global, status, group, catalog, product, start, end);
}

// FUNCTION: 0x0042E950
void Fesl::AccountService::vf40(TxnPacket *fields, __int64 userId, bool master, const char *id, const char *tag,
                                bool global, const char *status, const char *group, const char *catalog,
                                const char *product, FeslDate *start, FeslDate *end)
{
    const char *transaction = g_acctCmdNuGetEntitlementCount.name;
    fields->Clear();
    fields->SetMessageType(0x61636374);
    fields->SetString("TXN", transaction);
    FUN_0042B6D0(fields, userId, master, id, tag, global, status, group, catalog, product, start, end);
}
