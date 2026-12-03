// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "DirtySDK/NetConn.h"
#include "Fesl/TitleParametersImpl.h"
#include <string.h>
#include <stdlib.h>
#include "Fesl/DebugImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/RankingService.h"
#include "Fesl/SystemService.h"
#include "Fesl/TheaterService.h"
#include "DirtySDK/SocketLookup.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/ConnectionStateNotifier.h"
// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionSession.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

void FUN_00431FA0(Fesl::HostResolver::Callbacks *, int, int);

struct LookupCallback : Fesl::HostResolver::Callbacks
{
    __forceinline LookupCallback(void *target, const void *method, unsigned size)
    {
        callback = FUN_00431FA0;
        payload.context = target;
        memcpy(payload.bytes, method, size);
    }
};

__forceinline const char *Environment(int mode)
{
    switch (mode)
    {
    case 0:
        return "stest";
    case 1:
        return "";
    case 2:
        return "scert";
    default:
        return "";
    }
}

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct ConnectHub : ServiceHubImpl
{
    void FUN_00423460(short, int);
};

// Records the MAC address and starts a connection using the configured host or
// environment.
// From src/ThirdParty_Fesl/0x00428940_FUN_00428940.cpp
// FUNCTION: 0x00428940
void ServiceHubImpl::ConnectFesl()
{
    const char *mac = DirtySDK::NetConnGetMacAddressString();
    strncpy(macAddress, mac, sizeof(macAddress) - 1);
    GetService6()->RegisterHandlers();
    feslTransactor->stateNotifier->NotifyStateChange(1, 0);

    const Fesl::ServerInfoImpl *serverInfo = static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo());
    const char *host = serverInfo->GetFeslHostOverride();
    int port = serverInfo->GetFeslPort();

    typedef void (ConnectHub::*Method)(short, int);
    Method method;
    if (*host)
    {
        method = &ConnectHub::FUN_00423460;
        hostResolver->Lookup(host, port, LookupCallback(this, &method, sizeof(method)));
        return;
    }

    const char *locale = DAT_00C1DA20->GetSessionSettings()->locale;
    method = &ConnectHub::FUN_00423460;
    hostResolver->LookupService(serverInfo->GetClientString(), reinterpret_cast<int>(locale),
                                Environment(serverInfo->environment), port,
                                LookupCallback(this, &method, sizeof(method)));
}
