// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/NetConn.h"
#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/SystemService.h"
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/HostResolverImpl.h"
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/ServerInfoImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

struct LookupCallback : Fesl::HostResolver::Callbacks
{
    __forceinline LookupCallback(void *target, const void *method, unsigned size)
    {
        Fesl::MemberCallback::Dispatch fn = Fesl::FUN_00431FA0;
        memcpy(&callback, &fn, sizeof(callback));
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

// Runs each deferred call that has a callback, then empties the list.
// FUNCTION: 0x00428900
void ServiceHubImpl::FUN_00428900()
{
    DeferredCall *end = deferredCalls.end();
    for (DeferredCall *p = deferredCalls.begin(); p != end; ++p)
    {
        if (p->callback)
        {
            p->data = p->payload;
            p->callback(p);
        }
    }
    deferredCalls.clear();
}

// Records the MAC address and starts a connection using the configured host or
// environment.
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

    typedef void (ServiceHubImpl::*Method)(short, int);
    Method method;
    if (*host)
    {
        method = &ServiceHubImpl::FUN_00423460;
        hostResolver->Lookup(host, port, LookupCallback(this, &method, sizeof(method)));
        return;
    }

    const char *locale = DAT_00C1DA20->GetSessionSettings()->locale;
    method = &ServiceHubImpl::FUN_00423460;
    hostResolver->LookupService(serverInfo->GetClientString(), locale, Environment(serverInfo->environment), port,
                                LookupCallback(this, &method, sizeof(method)));
}
