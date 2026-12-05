// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/SystemService.h"
#include "DirtySDK/TagField.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <stdio.h>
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

inline Fesl::TxnPacket::TxnPacket(char *buffer, int size)
{
    data = buffer;
    capacity = size;
    length = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    if (buffer)
        *buffer = 0;
    packetMode = 4;
    encrypted = false;
    last = 0;
    first = 0;
    chunkCount = 1;
    ownsChunks = false;
}

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
}

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, char *buffer)
{
    const char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, buffer, 32, "");
        return true;
    }
    return false;
}

static __forceinline void NotifyConnected(TransactorImpl *transactor)
{
    transactor->stateNotifier->NotifyStateChange(4, 0);
}

// FUNCTION: 0x00426FE0
Fesl::LegacyCommand *Fesl::SystemService::vf04(Fesl::TxnPacket *fields)
{
    char buffer[32];
    if (!ReadTxn(fields, buffer))
        return 0;
    Fesl::LegacyCommand **entry = g_fsysCommandTable;
    while (*entry)
    {
        if (strcmp((*entry)->name, buffer) == 0)
            return *entry;
        ++entry;
    }
    return 0;
}

// Constructs and dispatches a temporary message.
// FUNCTION: 0x00427090
void Fesl::SystemService::HandlePing(void *)
{
    char buffer[32];
    TxnPacket fields(buffer, 32);
    Ping(&fields);
    vf00()->SendResponse(&fields);
}

// Maps the goodbye reason to an error and reports it.
// FUNCTION: 0x00427130
void Fesl::SystemService::HandleGoodbye(void *value)
{
    TxnPacket *owner = static_cast<TxnPacket *>(value);
    char buffer[256];
    const char *field = owner->Find("reason");
    int reason = field ? DirtySDK::TagFieldGetNumber(field, 0) : 0;
    int error = 0;
    if (reason == 4)
        error = -207;
    else if (reason == 2)
        error = -204;
    sprintf(buffer, "Goodbye received - code %i, err %i", reason, error);
    DAT_00C1DA20->ReportError(error, 4, 5, buffer);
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

// FUNCTION: 0x00427390 Fesl::SystemService::`scalar deleting destructor'

// Constructs the hub's handler for FESL system transactions and initializes its message names.
// FUNCTION: 0x00427400
Fesl::SystemService *FUN_00427400(::ServiceHubImpl *owner)
{
    return new Fesl::SystemService(owner);
}

// FUNCTION: 0x00427480
void __cdecl FUN_00427480(void *value, void *context)
{
    static_cast<Fesl::SystemService *>(context)->HandlePing(value);
}

// Forwards the first argument to HandleGoodbye on the second argument.
// FUNCTION: 0x00427490
void __cdecl FUN_00427490(void *value, void *object)
{
    static_cast<Fesl::SystemService *>(object)->HandleGoodbye(value);
}

// Sends a memory check result and notifies the listener on the first response.
// FUNCTION: 0x004274A0
void Fesl::SystemService::HandleMemCheck(TxnPacket *response)
{
    if (response->GetStatusValue() == 0)
    {
        MemCheckRequest check(response);
        char buffer[256];
        TxnPacket fields(buffer, 256);
        fields.Clear();
        fields.SetMessageType(0x66737973);
        fields.SetString("TXN", "MemCheck");
        fields.SetString("result", check.text);
        fields.SetUnk28((unk11 != 0) + 3);
        vf00()->SendResponse(&fields);
        if (unk10 && !unk11)
            NotifyConnected(vf00());
        unk11 = 1;
    }
}

TransactorImpl *Fesl::SystemService::vf00()
{
    return GetHub()->feslTransactor;
}

struct FeslHandler;
void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object);
void __cdecl FUN_0042C2C0(void *value, void *userData);

// The platform name Hello reports for the hub's title.
static __forceinline const char *ClientPlatform(::ServiceHubImpl *hub)
{
    const char *platform;
    switch (static_cast<const Fesl::TitleInfoImpl *>(
                static_cast<const Fesl::TitleParametersImpl *>(hub->GetTitleParameters())->GetTitleInfo())
                ->platformOverride)
    {
    case 0:
        platform = "PC";
        break;
    case 1:
        platform = "XBOX360";
        break;
    case 2:
        platform = "PS3";
        break;
    default:
        platform = "PC";
    }
    return platform;
}

// FUNCTION: 0x0042E9D0
void Fesl::SystemService::OnStateChange(int state, TransactorImpl *, int *)
{
    if (state == 3)
    {
        char buffer[256];
        TxnPacket request(buffer, 256);
        ::ServiceHubImpl *hub = GetHub();
        unk10 = false;
        unk11 = false;
        TitleInfoImpl *title = static_cast<TitleInfoImpl *>(DAT_00C1DA08->GetTitleInfo());
        const char *clientString = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetClientString();
        const char *clientType = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetUnk30();
        const char *locale = DAT_00C1DA20->GetSessionSettings()->locale;
        const char *platform = ClientPlatform(hub);
        Hello(&request, clientString, title->GetSKU(), locale, title->GetClientVersion(), "4.3.7.1.1", platform,
              clientType);
        vf00()->SendRaw(&request, FUN_0042C2B0, this, 10000);
    }
}

static __forceinline void RegisterSystemCommand(TransactorImpl *p, const Fesl::LegacyCommand *cmd,
                                                void(__cdecl *cb)(void *, void *), void *ctx)
{
    p->RegisterCommandHandler(cmd, cb, ctx);
}

// FUNCTION: 0x0042EB10
void Fesl::SystemService::RegisterHandlers()
{
    TransactorImpl *p = vf00();
    p->stateNotifier->AddListener(this, 0);
    RegisterSystemCommand(p, &g_fsysCmdPing, FUN_00427480, this);
    RegisterSystemCommand(p, &g_fsysCmdGoodbye, FUN_00427490, this);
    RegisterSystemCommand(p, &g_fsysCmdMemCheck, FUN_0042C2C0, this);
}
