// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/SocketLookup.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/TreeNode.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/SystemService.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/TxnService.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/TheaterTransactionTransport.h"
// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#include "Fesl/UserManagerImpl.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/RankingService.h"
#include "Fesl/TheaterService.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/ConnectionSession.h"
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

ServiceHubImpl *DAT_00C1D9E4 = 0;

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

// Stores connection details and reports the connection result.
// FUNCTION: 0x00423460
void ServiceHubImpl::FUN_00423460(short a, int b)
{
    if (b)
    {
        feslFields.address = b;
        feslFields.port = a;
        feslTransactor->stateNotifier->NotifyStateChange(2, 0);
        *reinterpret_cast<bool *>(&b) =
            !static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->IsSSLDisabled();
        int result = feslConnection->Connect(&feslFields, *reinterpret_cast<bool *>(&b));
        if (!result)
            return;
        b = result;
    }
    else
        b = -203;
    feslTransactor->stateNotifier->NotifyStateChange(0, &b);
}

// FUNCTION: 0x004252C0
Fesl::TxnService *Fesl::FeslTransactionTransport::vf14(::ServiceHubImpl *hub, Fesl::TxnPacket *fields)
{
    switch (fields->GetMessageType())
    {
    case 0x61636869:
        return static_cast<Fesl::TxnService *>(hub->services[1]);
    case 0x61636374:
        return static_cast<Fesl::TxnService *>(hub->services[0]);
    case 0x6173736f:
        return static_cast<Fesl::TxnService *>(hub->services[2]);
    case 0x626c6f62:
        return static_cast<Fesl::TxnService *>(hub->services[3]);
    case 0x63686e6b:
        return static_cast<Fesl::TxnService *>(hub->services[4]);
    case 0x636c7562:
        return static_cast<Fesl::TxnService *>(hub->services[5]);
    case 0x6664626b:
        return static_cast<Fesl::TxnService *>(hub->services[8]);
    case 0x66696c74:
        return static_cast<Fesl::TxnService *>(hub->services[15]);
    case 0x66706c61:
        return static_cast<Fesl::TxnService *>(hub->services[9]);
    case 0x66737973:
        return static_cast<Fesl::TxnService *>(hub->services[6]);
    case 0x6773756d:
        return static_cast<Fesl::TxnService *>(hub->services[10]);
    case 0x706e6f77:
        return static_cast<Fesl::TxnService *>(hub->services[13]);
    case 0x70726573:
        return static_cast<Fesl::TxnService *>(hub->services[14]);
    case 0x72616e6b:
        return static_cast<Fesl::TxnService *>(hub->services[16]);
    case 0x72656370:
        return static_cast<Fesl::TxnService *>(hub->services[17]);
    case 0x786d7367:
        return static_cast<Fesl::TxnService *>(hub->services[7]);
    default:
        return 0;
    }
}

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

bool DAT_00C1D9FE;

// Runs the service hub and network idle processing.
// FUNCTION: 0x0042EBD0
void FUN_0042EBD0()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    DAT_00C1D9FE = true;
    if (DAT_00C1DA20)
        DAT_00C1DA20->Tick();
    else
    {
        if (!hub)
        {
            DAT_00C1D9FE = false;
            return;
        }
        if (!(static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())->GetOptions() & 2))
            DirtySDK::NetConnIdle();
    }
    if (hub)
        hub->Idle();
    DAT_00C1D9FE = false;
}

// FUNCTION: 0x0042F920
Fesl::TitleParametersImpl *ServiceHubImpl::GetTitleParameters()
{
    return DAT_00C1DA08;
}

typedef ServiceHubImpl::Registrations::fixed_allocator_type RegistrationPool;

template <> RegistrationPool::fixed_node_pool(void *pNodeBuffer);

template <> RegistrationPool::fixed_node_pool(const RegistrationPool &x);

// FUNCTION: 0x0042F930
void *ServiceHubImpl::GetService0()
{
    return services[0];
}

// FUNCTION: 0x0042F940
void *ServiceHubImpl::GetService2()
{
    return services[2];
}

// FUNCTION: 0x0042F960
void *ServiceHubImpl::GetService7()
{
    return services[7];
}

// FUNCTION: 0x0042F970
void *ServiceHubImpl::GetService9()
{
    return services[9];
}

// FUNCTION: 0x0042F9A0
void *ServiceHubImpl::GetService14()
{
    return services[14];
}

// FUNCTION: 0x0042F9B0
void *ServiceHubImpl::GetService17()
{
    return services[17];
}

// FUNCTION: 0x0042F9D0
void *ServiceHubImpl::GetManager1()
{
    return managers[1];
}

// FUNCTION: 0x0042F9E0
void *ServiceHubImpl::GetManager3()
{
    return managers[3];
}

// FUNCTION: 0x0042F9F0
void *ServiceHubImpl::GetManager4()
{
    return managers[4];
}

// FUNCTION: 0x0042FA00
void *ServiceHubImpl::GetManager5()
{
    return managers[5];
}

__forceinline Fesl::ContainerAllocator::ContainerAllocator(const ContainerAllocator &other)
{
}

// FUNCTION: 0x0042FA10
void *ServiceHubImpl::GetManager8()
{
    return managers[8];
}

extern Fesl::TheaterTransactionTransport DAT_00BF1DE0;

Fesl::AriesConnection *FUN_00426D60(int size); // 0x00426D60

Fesl::TheaterService *FUN_004297C0(ServiceHubImpl *hub); // 0x004297C0

// FUNCTION: 0x0042FA20
void *ServiceHubImpl::GetManager6()
{
    return managers[6];
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

typedef void (ServiceHubImpl::*TheaterLookupCallback)(int, void *);

static __forceinline void MakeTheaterLookupCallbacks(Fesl::HostResolver::Callbacks &callbacks, ServiceHubImpl *receiver,
                                                     const void *member, unsigned size)
{
    callbacks.payload.context = receiver;
    callbacks.callback = reinterpret_cast<Fesl::HostResolver::Callback>(&Fesl::FUN_00431FA0);
    memcpy(callbacks.payload.bytes, member, size);
}

// FUNCTION: 0x0042FE80
ServiceHubImpl::ServiceHubImpl()
{
    memset(listeners, 0, sizeof(listeners));
    memset(services, 0, sizeof(services));
    memset(managers, 0, sizeof(managers));
    macAddress[0] = 0;
    feslTransactor = 0;
    theaterTransactor = 0;
    feslConnection = 0;
    theaterConnection = 0;
    hostResolver = 0;
    lastIdleTick = 0;
    reserved760 = 0;
}

// FUNCTION: 0x00430100
void ServiceHubImpl::FUN_00430100()
{
    if (services[18])
        goto done;
    theaterConnection = FUN_00426D60(0x1fa0);
    theaterConnection->SetTimeout(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(0x36d0, 0);
    else
        p = malloc(0x36d0);
    theaterTransactor = p ? new (p) TransactorImpl(this) : 0;
    theaterConnection->SetListener(theaterTransactor);
    theaterTransactor->transport = theaterConnection;
    theaterTransactor->transactionTransport = &DAT_00BF1DE0;
    Fesl::IdleListener *q = theaterTransactor;
    for (int i = 0; i < 16; ++i)
    {
        if (!listeners[i])
        {
            listeners[i] = q;
            void *result = FUN_004297C0(this);
            _ReadWriteBarrier();
            services[18] = result;
        done:
            _ReadWriteBarrier();
            return;
        }
    }
    services[18] = FUN_004297C0(this);
}

typedef ServiceHubImpl::Registrations RegistrationMap;

typedef RegistrationMap::iterator RegistrationIterator;

template __forceinline RegistrationIterator::rbtree_iterator(const node_type *pNode);

template __forceinline RegistrationIterator::rbtree_iterator(const iterator &x);

template __forceinline RegistrationIterator &RegistrationIterator::operator++();

template __forceinline RegistrationIterator::pointer RegistrationIterator::operator->() const;

typedef RegistrationMap::base_type::base_type RegistrationTree;

template __forceinline RegistrationIterator RegistrationTree::find(const int &);

// Starts the theater lookup at the configured host and port, or through the
// lookup manager's fallback with the session locale.
// FUNCTION: 0x00430210
void ServiceHubImpl::StartTheaterLookup()
{
    FUN_00430100();
    theaterTransactor->stateNotifier->NotifyStateChange(1, 0);

    const Fesl::ServerInfoImpl *source = static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo());
    const char *host = source->GetTheaterHostOverride();
    int port = source->GetTheaterPortOverride();
    if (*host)
    {
        if (port <= 0)
            port = 14300;
        TheaterLookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        Fesl::HostResolver::Callbacks callbacks;
        MakeTheaterLookupCallbacks(callbacks, this, &method, sizeof(method));
        hostResolver->Lookup(host, port, callbacks);
    }
    else
    {
        Fesl::SessionSettings *settings = DAT_00C1DA20->GetSessionSettings();
        TheaterLookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        Fesl::HostResolver::Callbacks callbacks;
        MakeTheaterLookupCallbacks(callbacks, this, &method, sizeof(method));
        Fesl::HostResolverImpl *lookup = hostResolver;
        lookup->vf10((int)source->GetClientString(), (int)settings->locale, port, callbacks);
    }
}

// FUNCTION: 0x00430B10
ServiceHubImpl *FUN_00430B10()
{
    if (!DAT_00C1D9E4)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *memory;
        if (DAT_00C1D9E0)
            memory = DAT_00C1D9E0->vf07_Allocate(sizeof(ServiceHubImpl), 0);
        else
            memory = malloc(sizeof(ServiceHubImpl));
        if (memory)
            DAT_00C1D9E4 = new (memory) ServiceHubImpl;
        else
            DAT_00C1D9E4 = 0;
    }
    return DAT_00C1D9E4;
}

// Collect the matching keys before erasing their registrations from the tree.
// FUNCTION: 0x00430B70
void ServiceHubImpl::RemoveRegistrations(int value)
{
    Fesl::IntVector keys;
    for (Registrations::iterator it = registrations.begin(); it != registrations.end(); ++it)
    {
        if (it->second.target->value == value)
            keys.Append(it->first);
    }
    for (int *key = keys.Begin(); key != keys.End(); ++key)
        registrations.erase(*key);
}

// FUNCTION: 0x005CF910
Fesl::SystemService *ServiceHubImpl::GetService6()
{
    return static_cast<Fesl::SystemService *>(services[6]);
}

// FUNCTION: 0x00844F90
void *ServiceHubImpl::GetService16()
{
    return services[16];
}

// FUNCTION: 0x00844FA0
void *ServiceHubImpl::GetService13()
{
    return services[13];
}

// FUNCTION: 0x00866CA0
void *ServiceHubImpl::GetService8()
{
    return services[8];
}

// FUNCTION: 0x0086E100
void *ServiceHubImpl::GetService10()
{
    return services[10];
}

// Folded service/manager getters on ServiceHubImpl (vftable 0x00AE4968).
void *ServiceHubImpl::GetService1()
{
    return services[1];
}

void *ServiceHubImpl::GetService3()
{
    return services[5];
}

void *ServiceHubImpl::GetService4()
{
    return services[4];
}

void *ServiceHubImpl::GetService5()
{
    return services[3];
}

void *ServiceHubImpl::GetService11()
{
    return services[11];
}

void *ServiceHubImpl::GetService12()
{
    return services[12];
}

void *ServiceHubImpl::GetService15()
{
    return services[18];
}

void *ServiceHubImpl::GetService18()
{
    return services[15];
}

void *ServiceHubImpl::GetManager0()
{
    return managers[0];
}

void *ServiceHubImpl::GetManager2()
{
    return managers[2];
}

void *ServiceHubImpl::GetManager7()
{
    return managers[7];
}
