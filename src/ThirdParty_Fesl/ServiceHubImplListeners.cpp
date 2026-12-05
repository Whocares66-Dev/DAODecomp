// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/ConnectionStateNotifier.h"

extern ServiceHubImpl *DAT_00C1D9E4;

// FUNCTION: 0x0041E250
ServiceHubImpl *FUN_0041E250()
{
    return DAT_00C1D9E4;
}

// FUNCTION: 0x0041E2B0
unsigned int ServiceHubImpl::vf54()
{
    if (hostResolver != 0)
        return reinterpret_cast<unsigned int>(hostResolver->GetDomainPartition());
    return 0;
}

// FUNCTION: 0x0041E2D0
void ServiceHubImpl::AddIdleListener(Fesl::IdleListener *listener)
{
    AddListener(listener);
}

// From src/ThirdParty_Fesl/0x0041E300_FUN_0041E300.cpp
// Clears the slot holding listener, if any.
// FUNCTION: 0x0041E300
void ServiceHubImpl::RemoveListener(Fesl::IdleListener *listener)
{
    for (int i = 0; i < 16; ++i)
    {
        if (listeners[i] == listener)
        {
            listeners[i] = 0;
            return;
        }
    }
}

// From src/ThirdParty_Fesl/0x0041E330_FUN_0041E330.cpp
// Removes the transactor's idle listener and releases the transactor, the transport and the lookup manager.
// FUNCTION: 0x0041E330
void ServiceHubImpl::ShutdownTransport()
{
    if (feslConnection)
    {
        RemoveListener(feslTransactor);
        delete feslTransactor;
        feslTransactor = 0;
        delete feslConnection;
        feslConnection = 0;
        delete hostResolver;
        hostResolver = 0;
    }
}

// FUNCTION: 0x0041E430
void ServiceHubImpl::DisconnectFesl()
{
    int result = -205;
    if (TransactorImpl *t = feslTransactor)
    {
        t->stateNotifier->NotifyStateChange(0, &result);
        feslConnection->Close();
    }
    if (TransactorImpl *t = theaterTransactor)
    {
        t->stateNotifier->NotifyStateChange(0, &result);
        theaterConnection->Close();
    }
}
