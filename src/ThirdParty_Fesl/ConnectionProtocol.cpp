#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/FeslUnknown_0041CBB0.h"
#include "Fesl/TitleParameters.h"
#include "DirtySDK/TagField.h"
#include <string.h>

extern void *DAT_00bf1178;
extern void *DAT_00bf1840;
extern const char *DAT_00bf1844;
extern int DAT_00bf1848;
extern void *DAT_00bf184c;
extern const char *DAT_00bf1850;
extern int DAT_00bf1854;
extern void *DAT_00bf1858;
extern const char *DAT_00bf185c;
extern int DAT_00bf1860;
extern void *DAT_00bf1864;
extern const char *DAT_00bf1868;
extern int DAT_00bf186c;
extern void *DAT_00bf1870;
extern const char *DAT_00bf1874;
extern int DAT_00bf1878;
extern void *DAT_00bf187c;
extern const char *DAT_00bf1880;
extern int DAT_00bf1884;
extern bool DAT_00c1d9f2;

extern const char DAT_00AE31D8[], DAT_00AE2EF0[], DAT_00AE3AEC[], DAT_00AE3AE4[], DAT_00ADFF52[];
extern Fesl::LegacyCommand *PTR_PTR_00bf117c[];
extern Fesl::TitleParameters *DAT_00C1DA08;

// FUNCTION: 0x00422740
void FUN_00422740()
{
    if (!DAT_00c1d9f2)
    {
        DAT_00bf1840 = DAT_00bf1178;
        DAT_00bf1844 = "Hello";
        DAT_00bf1848 = 0;
        DAT_00bf184c = DAT_00bf1178;
        DAT_00bf1850 = "Ping";
        DAT_00bf1854 = 0;
        DAT_00bf1858 = DAT_00bf1178;
        DAT_00bf185c = "Goodbye";
        DAT_00bf1860 = 0;
        DAT_00bf1864 = DAT_00bf1178;
        DAT_00bf1868 = "Suicide";
        DAT_00bf186c = 0;
        DAT_00bf1870 = DAT_00bf1178;
        DAT_00bf1874 = "MemCheck";
        DAT_00bf1878 = 0;
        DAT_00bf187c = DAT_00bf1178;
        DAT_00bf1880 = "GetPingSites";
        DAT_00bf1884 = 0;
        DAT_00c1d9f2 = true;
    }
}

static __forceinline bool ReadTxn(Fesl::FeslUnknown_0041F960 *fields, int *buffer)
{
    unsigned char *txn = fields->FUN_0041FC40("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, reinterpret_cast<unsigned char *>(buffer), 32, (unsigned char *)"");
        return true;
    }
    return false;
}

// FUNCTION: 0x00426FE0
Fesl::LegacyCommand *__stdcall FUN_00426FE0(Fesl::FeslUnknown_0041F960 *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = PTR_PTR_00bf117c;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x004271B0
void __stdcall FUN_004271B0(Fesl::FeslUnknown_0041F960 *fields, const char *clientString, const char *sku,
                            const char *locale, const char *clientVersion, const char *sdkVersion,
                            const char *clientPlatform, const char *clientType)
{
    const Fesl::FeslUnknown_0041CBB0 *parameters =
        static_cast<const Fesl::FeslUnknown_0041CBB0 *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned fragmentSize = parameters->GetPacketFragmentationSize();
    const char *txn = DAT_00bf1844;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x66737973);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("clientString", clientString);
    fields->FUN_00424690("sku", sku);
    fields->FUN_00424690("locale", locale);
    fields->FUN_00424690("clientPlatform", clientPlatform);
    fields->FUN_00424690("clientVersion", clientVersion);
    fields->FUN_00424690("SDKVersion", sdkVersion);
    fields->FUN_00424690("protocolVersion", "2.0");
    fields->FUN_00424580("fragmentSize", fragmentSize);
    fields->SetUnk28(3);
    if (clientType)
        fields->FUN_00424690("clientType", clientType);
}

// FUNCTION: 0x004272A0
void __stdcall FUN_004272A0(Fesl::FeslUnknown_0041F960 *receiver, int reasonCode, const char *message)
{
    const char *txnValue = DAT_00bf185c;
    receiver->FUN_0041FE20();
    receiver->SetMessageType(0x66737973);
    receiver->FUN_00424690(DAT_00AE31D8, txnValue);
    const char *reason = reasonCode != 5 ? DAT_00ADFF52 : DAT_00AE3AEC;
    receiver->FUN_00424690(DAT_00AE2EF0, reason);
    receiver->FUN_00424690(DAT_00AE3AE4, message);
}

// FUNCTION: 0x00427300
void __stdcall FUN_00427300(Fesl::FeslUnknown_0041F960 *p)
{
    const char *context = DAT_00bf1880;
    p->FUN_0041FE20();
    p->SetMessageType(0x66737973);
    p->FUN_00424690("TXN", context);
}

// FUNCTION: 0x00427330
void __stdcall FUN_00427330(Fesl::FeslUnknown_0041F960 *txn)
{
    const char *value = DAT_00bf1850;
    txn->FUN_0041FE20();
    txn->SetMessageType(0x66737973);
    txn->FUN_00424690("TXN", value);
}

// FUNCTION: 0x00427360
void __stdcall FUN_00427360(Fesl::FeslUnknown_0041F960 *fields)
{
    const char *value = DAT_00bf1868;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x66737973);
    fields->FUN_00424690(DAT_00AE31D8, value);
}

void *DAT_00bf1178 = (void *)"fsys";
void *DAT_00bf1840 = (void *)"";
const char *DAT_00bf1844;
int DAT_00bf1848;
void *DAT_00bf184c = (void *)"";
const char *DAT_00bf1850;
int DAT_00bf1854;
void *DAT_00bf1858 = (void *)"";
const char *DAT_00bf185c;
int DAT_00bf1860;
void *DAT_00bf1864 = (void *)"";
const char *DAT_00bf1868;
int DAT_00bf186c;
void *DAT_00bf1870 = (void *)"";
const char *DAT_00bf1874;
int DAT_00bf1878;
void *DAT_00bf187c = (void *)"";
const char *DAT_00bf1880;
int DAT_00bf1884;
bool DAT_00c1d9f2;
const char DAT_00AE3AE4[] = "message";
const char DAT_00AE2EF0[] = "reason";
const char DAT_00AE3AEC[] = "GOODBYE_CLIENT_NORMAL";
