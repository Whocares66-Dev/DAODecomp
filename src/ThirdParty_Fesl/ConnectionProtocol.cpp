// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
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

extern const char DAT_00AE31D8[], DAT_00AE2EF0[], DAT_00AE3AEC[], DAT_00AE3AE4[];
extern Fesl::LegacyCommand *PTR_PTR_00bf117c[];
extern Fesl::TitleParametersImpl *DAT_00C1DA08;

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

// FUNCTION: 0x00426FE0
Fesl::LegacyCommand *__stdcall FUN_00426FE0(Fesl::TxnPacket *fields)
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
void __stdcall FUN_004271B0(Fesl::TxnPacket *fields, const char *clientString, const char *sku,
                            const char *locale, const char *clientVersion, const char *sdkVersion,
                            const char *clientPlatform, const char *clientType)
{
    const Fesl::FrameworkParameters *parameters =
        static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned fragmentSize = parameters->GetPacketFragmentationSize();
    const char *txn = DAT_00bf1844;
    fields->Clear();
    fields->SetMessageType(0x66737973);
    fields->SetString("TXN", txn);
    fields->SetString("clientString", clientString);
    fields->SetString("sku", sku);
    fields->SetString("locale", locale);
    fields->SetString("clientPlatform", clientPlatform);
    fields->SetString("clientVersion", clientVersion);
    fields->SetString("SDKVersion", sdkVersion);
    fields->SetString("protocolVersion", "2.0");
    fields->SetNumber("fragmentSize", fragmentSize);
    fields->SetUnk28(3);
    if (clientType)
        fields->SetString("clientType", clientType);
}

// FUNCTION: 0x004272A0
void __stdcall FUN_004272A0(Fesl::TxnPacket *receiver, int reasonCode, const char *message)
{
    const char *txnValue = DAT_00bf185c;
    receiver->Clear();
    receiver->SetMessageType(0x66737973);
    receiver->SetString(DAT_00AE31D8, txnValue);
    const char *reason = reasonCode != 5 ? "" : DAT_00AE3AEC;
    receiver->SetString(DAT_00AE2EF0, reason);
    receiver->SetString(DAT_00AE3AE4, message);
}

// FUNCTION: 0x00427300
void __stdcall FUN_00427300(Fesl::TxnPacket *p)
{
    const char *context = DAT_00bf1880;
    p->Clear();
    p->SetMessageType(0x66737973);
    p->SetString("TXN", context);
}

// FUNCTION: 0x00427330
void __stdcall FUN_00427330(Fesl::TxnPacket *txn)
{
    const char *value = DAT_00bf1850;
    txn->Clear();
    txn->SetMessageType(0x66737973);
    txn->SetString("TXN", value);
}

// FUNCTION: 0x00427360
void __stdcall FUN_00427360(Fesl::TxnPacket *fields)
{
    const char *value = DAT_00bf1868;
    fields->Clear();
    fields->SetMessageType(0x66737973);
    fields->SetString(DAT_00AE31D8, value);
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
