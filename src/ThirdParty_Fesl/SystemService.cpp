// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TxnPacket.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/SystemService.h"
#include "ServiceHubImpl.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/TagField.h"
#include <string.h>

namespace Fesl
{
const char *g_fsysDomain = "fsys";
LegacyCommand g_fsysCmdHello = {"", 0, 0};
LegacyCommand g_fsysCmdPing = {"", 0, 0};
LegacyCommand g_fsysCmdGoodbye = {"", 0, 0};
LegacyCommand g_fsysCmdSuicide = {"", 0, 0};
LegacyCommand g_fsysCmdMemCheck = {"", 0, 0};
LegacyCommand g_fsysCmdGetPingSites = {"", 0, 0};
bool g_fsysCommandsInitialized;
LegacyCommand *g_fsysCommandTable[] = {
    &g_fsysCmdHello,
    &g_fsysCmdPing,
    &g_fsysCmdGoodbye,
    &g_fsysCmdSuicide,
    &g_fsysCmdMemCheck,
    &g_fsysCmdGetPingSites,
    0,
};
} // namespace Fesl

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
Fesl::LegacyCommand *Fesl::SystemService::vf04(Fesl::TxnPacket *fields)
{
    int buffer[8];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = g_fsysCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, reinterpret_cast<char *>(buffer)) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// FUNCTION: 0x004271B0
void Fesl::SystemService::Hello(Fesl::TxnPacket *fields, const char *clientString, const char *sku, const char *locale,
                                const char *clientVersion, const char *sdkVersion, const char *clientPlatform,
                                const char *clientType)
{
    const Fesl::FrameworkParameters *parameters =
        static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned fragmentSize = parameters->GetPacketFragmentationSize();
    const char *txn = g_fsysCmdHello.name;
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
void Fesl::SystemService::Goodbye(Fesl::TxnPacket *receiver, int reasonCode, const char *message)
{
    const char *txnValue = g_fsysCmdGoodbye.name;
    receiver->Clear();
    receiver->SetMessageType(0x66737973);
    receiver->SetString("TXN", txnValue);
    const char *reason = reasonCode != 5 ? "" : "GOODBYE_CLIENT_NORMAL";
    receiver->SetString("reason", reason);
    receiver->SetString("message", message);
}

// FUNCTION: 0x00427300
void Fesl::SystemService::vf1C(Fesl::TxnPacket *p)
{
    const char *context = g_fsysCmdGetPingSites.name;
    p->Clear();
    p->SetMessageType(0x66737973);
    p->SetString("TXN", context);
}

// FUNCTION: 0x00427330
void Fesl::SystemService::Ping(Fesl::TxnPacket *txn)
{
    const char *value = g_fsysCmdPing.name;
    txn->Clear();
    txn->SetMessageType(0x66737973);
    txn->SetString("TXN", value);
}

// FUNCTION: 0x00427360
void Fesl::SystemService::vf18(Fesl::TxnPacket *fields)
{
    const char *value = g_fsysCmdSuicide.name;
    fields->Clear();
    fields->SetMessageType(0x66737973);
    fields->SetString("TXN", value);
}

// Constructs the hub's handler for FESL system transactions and initializes its message names.
// FUNCTION: 0x00427400
Fesl::SystemService *FUN_00427400(::ServiceHubImpl *owner)
{
    return new Fesl::SystemService(owner);
}

// FUNCTION: 0x00427390 Fesl::SystemService::`scalar deleting destructor'

int Fesl::SystemService::vf00()
{
    return reinterpret_cast<int>(GetHub()->feslTransactor);
}
