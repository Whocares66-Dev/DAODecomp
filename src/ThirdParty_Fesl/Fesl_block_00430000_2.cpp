// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
// This unit uses the emitted key methods in 0x00431A30.
#pragma inline_depth(0)
#include "Fesl/FeslUnknown_004424B0.h"
#pragma inline_depth()
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/HostResolver.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/TheaterTransactionTransport.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/TheaterService.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/ConnectionState18.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/ServerInfoImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include <EASTL/string.h>
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::TheaterTransactionTransport DAT_00BF1DE0;

Fesl::AriesConnection *FUN_00426D60(int size);           // 0x00426D60
Fesl::TheaterService *FUN_004297C0(ServiceHubImpl *hub); // 0x004297C0

__forceinline Fesl::StateHandler::~StateHandler()
{
}

// From src/ThirdParty_Fesl/0x00430100_FUN_00430100.cpp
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
    IdleListener *q = theaterTransactor;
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

// From src/ThirdParty_Fesl/0x00430210_FUN_00430210.cpp
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (ServiceHubImpl::*LookupCallback)(int, void *);

// The lookup callback descriptor: FUN_00431FA0 calls the member function copied into the payload.
static __forceinline void MakeLookupCallbacks(HostResolver::Callbacks &callbacks, ServiceHubImpl *receiver,
                                              const void *member, unsigned size)
{
    callbacks.payload.context = receiver;
    callbacks.callback = reinterpret_cast<HostResolver::Callback>(&FUN_00431FA0);
    memcpy(callbacks.payload.bytes, member, size);
}

// Starts the theater lookup at the configured host and port, or through the
// lookup manager's fallback with the session locale.
// FUNCTION: 0x00430210
void ServiceHubImpl::StartTheaterLookup()
{
    FUN_00430100();
    theaterTransactor->stateNotifier->NotifyStateChange(1, 0);

    const ServerInfoImpl *source = static_cast<const ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo());
    const char *host = source->GetTheaterHostOverride();
    int port = source->GetTheaterPortOverride();
    if (*host)
    {
        if (port <= 0)
            port = 14300;
        LookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        HostResolver::Callbacks callbacks;
        MakeLookupCallbacks(callbacks, this, &method, sizeof(method));
        hostResolver->Lookup(host, port, callbacks);
    }
    else
    {
        SessionSettings *settings = DAT_00C1DA20->GetSessionSettings();
        LookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        HostResolver::Callbacks callbacks;
        MakeLookupCallbacks(callbacks, this, &method, sizeof(method));
        HostResolverImpl *lookup = hostResolver;
        lookup->vf10((int)source->GetClientString(), (int)settings->locale, port, callbacks);
    }
}

#pragma inline_depth(0)
// Verify the out-of-line key methods used by this caller.
// FUNCTION: 0x00442230 Fesl::UserKey::`scalar deleting destructor'
// FUNCTION: 0x004424B0 Fesl::UserKey::UserKey
// FUNCTION: 0x004424E0 Fesl::UserKey::~UserKey

// FUNCTION: 0x00431A30
void ConnectionStateMachine::SetAccountSession(const char *text, const char *name, __int64 id)
{
    char *dst = text84;
    if (!text)
        *dst = 0;
    else
        strncpy(dst, text, 0x80);
    typedef UserKey Key;
    union {
        __int64 alignment;
        unsigned words[sizeof(Key) / sizeof(unsigned)];
    } storage;
    Key *key = reinterpret_cast<Key *>(storage.words);
    // VC8 allows explicit construction in this aligned local storage.
    key->Key::UserKey(0, 0);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    static_cast<UserManagerImpl *>(hub->GetManager5())->UpdateUserInfo(key, id, name);
    key->Key::~Key();
    _ReadWriteBarrier();
}
#pragma inline_depth()

// From src/ThirdParty_Fesl/0x00431B50_FUN_00431B50.cpp
// Linear search of the list for the entry whose code equals the given string.
// FUNCTION: 0x00431B50
CountryTableInterface::Entry *CountryTable::FindByCode(const char *code)
{
    for (unsigned int i = 0; i < GetCount(); i++)
    {
        Entry *item = GetAt(i);
        if (strcmp(item->code, code) == 0)
            return item;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00433270_FUN_00433270.cpp
// The string copy the FESL callers share. The exe's AllocateSelf(n + 1) is inline here.
// FUNCTION: 0x00433270 eastl::basic_string<char>::RangeInitialize
template <> inline __declspec(noinline) void eastl::string::RangeInitialize(const char *pBegin, const char *pEnd)
{
    const size_type n = (size_type)(pEnd - pBegin);
    const size_type capacity = n + 1;
    if (capacity > 1)
    {
        mpBegin = DoAllocate(capacity);
        mpEnd = mpBegin;
        mpCapacity = mpBegin + capacity;
    }
    else
        AllocateSelf();
    mpEnd = CharStringUninitializedCopy(pBegin, pEnd, mpBegin);
    *mpEnd = 0;
}

namespace
{
struct StringRangeInitAccess : eastl::string
{
    using eastl::string::RangeInitialize;
};
} // namespace

void EmitStringRangeInitialize(eastl::string *s, const char *pBegin, const char *pEnd)
{
    static_cast<StringRangeInitAccess *>(s)->RangeInitialize(pBegin, pEnd);
}
