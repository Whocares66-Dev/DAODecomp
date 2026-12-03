// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <stddef.h>
#include "DirtySDK/NetConn.h"
#include "Fesl/FeslDateTime.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/ConnectionState3.h"
#include "Fesl/ConnectionState5.h"
#include "Fesl/CountryTable.h"
#include "Fesl/TextList.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "ServiceHubImpl.h"
#include <EASTL/sort.h>
#include "TransactorImpl.h"

using namespace Fesl;

// The out-of-line reserve body (0x00434E40, shared by the FESL pointer vectors).
template <> void CountryStore::Entries::reserve(CountryStore::Entries::size_type);

// The listener dispatches resolve to the folded out-of-line bodies (0x00438090, 0x004380E0).
extern template void ListenerList::Notify1<ConnectionListener>(void (ConnectionListener::*)(int), int);
extern template void ListenerList::Notify<ConnectionLifecycleListener>(void (ConnectionLifecycleListener::*)());
extern template void ListenerList::Notify3<ConnectionListener, int, int, int>(void (ConnectionListener::*)(int, int,
                                                                                                           int),
                                                                              int, int, int);

static __forceinline ListenerList *ListenersOf(ConnectionStateMachine *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}
static __forceinline void NotifyAuthFailed(ConnectionStateMachine *owner, int code)
{
    ListenersOf(owner)->Notify3(&ConnectionListener::OnAuthFailed, code, 0, 0);
}
static __forceinline void NotifyLoginFailed(ConnectionStateMachine *owner, int code)
{
    ListenersOf(owner)->Notify3(&ConnectionListener::OnLoginFailed, code, 0, 0);
}
// The slot-2 notice is expanded inline (the vcall thunk 0x00437B80 called per entry).
static __forceinline void NotifyConnectionReady(ListenerList *l)
{
    void (ConnectionListener::*callback)() = &ConnectionListener::vf08;
    void **p = l->entries.first;
    void **end = l->entries.last;
    ++l->dispatchDepth;
    while (p != end)
    {
        if (*p)
            (static_cast<ConnectionListener *>(*p)->*callback)();
        ++p;
    }
    if (l->extraEntry)
        (static_cast<ConnectionListener *>(l->extraEntry)->*callback)();
    --l->dispatchDepth;
}
// Slot 18 takes the session's account.
static __forceinline void NotifyAccountCreated(ConnectionStateMachine *owner, int account)
{
    ListenersOf(owner)->Notify1(&ConnectionListener::OnAccountCreated, account);
}

int FUN_0041E7E0(int, int, int);

// The exe passes three arguments (include/DirtySDK/NetConn.h declares NetConnConnect without them).
extern const char *g_localeCodes[];
void *FUN_0041E210(size_t);

// From src/ThirdParty_Fesl/0x004340E0_FUN_004340E0.cpp
// FUNCTION: 0x004340E0
void Fesl::ConnectionState5::OnActivate(int unused)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 1;
    DAT_00C1DA20->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf14);
    ListenerList *list = DAT_00C1DA20->GetStateListeners();
    bool ok = true;
    unsigned i = 0;
    while (ok && i < list->GetCount())
    {
        ConnectionLifecycleListener *p = static_cast<ConnectionLifecycleListener *>(list->entries.first[i]);
        int state = p->vf28();
        if (state == 5)
        {
            ConnectionStateMachine *target = static_cast<ConnectionStateMachine *>(dispatcher);
            int value = p->vf30();
            target->ReportError(value, 3, 5, "");
            return;
        }
        ok = state == 0 || state == 3;
        ++i;
    }
    if (ok)
    {
        static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 2;
        NotifyConnectionReady(ListenersOf(static_cast<ConnectionStateMachine *>(dispatcher)));
        dispatcher->EnterState(0x11, 0);
    }
}
// From src/ThirdParty_Fesl/0x00434480_FUN_00434480.cpp
// FUNCTION: 0x00434480
void Fesl::ConnectionState8::FUN_00434480(TxnPacket *response, int unused)
{
    if (response->HasError())
    {
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned code = response->GetStatus();
        if (code == 0xa0 || code == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, code);
        NotifyAuthFailed(owner, code);
    }
    else
    {
        LoginCredentials login(data.text04, data.text84, data.textA4, data.encrypted);
        dispatcher->EnterState(7, reinterpret_cast<int>(&login));
    }
}

// From src/ThirdParty_Fesl/0x00434D90_FUN_00434D90.cpp
// FUNCTION: 0x00434D90
void Fesl::ConnectionState3::OnActivate(int unused)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success)
    {
        connected = success;
        static_cast<ConnectionStateMachine *>(dispatcher)->ReportError(0xffffff37, 2, 5, "");
    }
}
// From src/ThirdParty_Fesl/0x00435070_FUN_00435070.cpp
// FUNCTION: 0x00435070
Fesl::ConnectionSession::ConnectionSession() : settings(g_localeCodes[0])
{
    void *memory = FUN_0041E210(sizeof(CountryTable));
    countries = memory ? new (memory) CountryTable : 0;
    memory = FUN_0041E210(sizeof(TextList));
    list04 = memory ? new (memory) TextList : 0;
    memory = FUN_0041E210(sizeof(TextList));
    list08 = memory ? new (memory) TextList : 0;
    account = new AccountInfo;
    text46C[0] = 0;
    name86C[0] = 0;
    termsOfService = 0;
}

// From src/ThirdParty_Fesl/0x00435150_FUN_00435150.cpp
// FUNCTION: 0x00435150 Fesl::TextList::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00435190_FUN_00435190.cpp
// FUNCTION: 0x00435190
Fesl::ConnectionStateMachine::ConnectionStateMachine(::ServiceHubImpl *hubArg, unsigned flags)
    : overrideListeners(0), connectionState(0), networkState(0), hub(hubArg), pendingOps(0), closing(0),
      transportConnected(0), authBypassed(0), flags12C(flags), connectionMode(0), keepNetworkUp(0)
{
    text84First = 0;
    void *p = FUN_0041E210(sizeof(ConnectionSession));
    session = p ? new (p) ConnectionSession : 0;
    sessionText[0] = 0;
    tosVersion[0] = 0;
}

// From src/ThirdParty_Fesl/0x00435620_FUN_00435620.cpp
// FUNCTION: 0x00435620
void Fesl::ConnectionState11::FUN_00435620(TxnPacket *response, int unused)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    pendingRequestId = 0;
    AccountInfo *account = owner->session->account;
    unsigned int result = response->GetStatus();
    if (result == 0)
    {
        LoginCredentials login(account->name, account->password, flag1A);
        dispatcher->EnterState(7, reinterpret_cast<int>(&login));
        return;
    }
    if (result == 0x15)
    {
        result = FUN_004346A0(response);
        if (result == 0x15)
            return;
    }
    owner = static_cast<ConnectionStateMachine *>(dispatcher);
    if (result == 0xa0 || result == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, result);
    NotifyLoginFailed(owner, result);
}

// From src/ThirdParty_Fesl/0x00435990_FUN_00435990.cpp
// FUNCTION: 0x00435990
void Fesl::CountryStore::Reserve(int count)
{
    Clear();
    if (!entries)
    {
        Entries *p = (Entries *)Fesl::Allocator::GetInstance()->vf07_Allocate(sizeof(Entries), 0);
        entries = p;
        if (p)
            new (p) Entries;
    }
    if (count > 0)
        entries->reserve(count);
}

// From src/ThirdParty_Fesl/0x00435C30_FUN_00435C30.cpp
// FUNCTION: 0x00435C30 Fesl::ConnectionStateMachine::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00436380_FUN_00436380.cpp
// Initialises from an optional kind-5 node, either starting a request or
// deferring via callback list.
// FUNCTION: 0x00436380
void Fesl::ConnectionState11::OnActivate(int value)
{
    pendingRequestId = 0;
    clearText = 0;
    Activation *node = reinterpret_cast<Activation *>(value);
    Activation *p = node ? (node->type == 5 ? node : 0) : 0;
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    AccountInfo *account = owner->session->account;
    if (p)
    {
        createFlags = p->createFlags;
        if (p->send)
        {
            FUN_00436020(account, p->unknown9);
            return;
        }
    }
    else
    {
        createFlags = 0;
    }
    NotifyAccountCreated(owner, reinterpret_cast<int>(account));
}

// From src/ThirdParty_Fesl/0x00436A50_FUN_00436A50.cpp
// FUNCTION: 0x00436A50
void Fesl::ByteStream::ReadBytes(void *out, unsigned size)
{
    if (size != 0)
    {
        if (position + size > capacity)
        {
            error = -1004;
            return;
        }
        memcpy(out, data + position, size);
        position += size;
    }
}

// From src/ThirdParty_Fesl/0x00436FA0_FUN_00436FA0.cpp
// Serializes the two fields and submits them when the service is in state 4
// or 5.
// FUNCTION: 0x00436FA0
void Fesl::FeslUnknown_00436F30::vf38()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        int buffer[64];
        TxnPacket request((unsigned char *)buffer, 256);
        const char *p = name;
        static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->EvalAchievements(&request, &owner, &p, 1);
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->Send(&request);
    }
}

// From src/ThirdParty_Fesl/0x00437AD0_FUN_00437AD0.cpp
// FUNCTION: 0x00437AD0
Fesl::AwardHistoryRecord &Fesl::AwardHistoryRecord::operator=(const AwardHistoryRecord &other)
{
    owner = other.owner;
    date = other.date;
    count = other.count;
    for (int i = 0; i < 0x20; ++i)
        name[i] = other.name[i];
    for (int j = 0; j < 0x20; ++j)
        group[j] = other.group[j];
    return *this;
}

// From src/ThirdParty_Fesl/0x00437E70_FUN_00437E70.cpp
// Sorts records in a linked range using the supplied comparison.
typedef eastl::list<Fesl::AchievementHistoryEntry>::iterator HistoryIterator;
typedef bool(__cdecl *HistoryOrder)(Fesl::AchievementHistoryEntry, Fesl::AchievementHistoryEntry);

// The award history sort (FeslUnknown_004384C0::Sort, 0x004383A0) with the by-value adaptor 0x00437BB0.
// FUNCTION: 0x00437E70 eastl::insertion_sort
template void eastl::insertion_sort(HistoryIterator, HistoryIterator, HistoryOrder);
