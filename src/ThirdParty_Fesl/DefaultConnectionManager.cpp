// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/LoginActivation.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/TextList.h"
#include "ServiceHubImpl.h"
#include "Fesl/ConnectionListener.h"
#include "DirtySDK/NetConn.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/CountryTable.h"
#include "Fesl/CountryActivation.h"
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/ConnectionState0.h"
#include "Fesl/ConnectionState1.h"
#include "Fesl/ConnectionState2.h"
#include "Fesl/ConnectionState3.h"
#include "Fesl/ConnectionState4.h"
#include "Fesl/ConnectionState5.h"
#include "Fesl/ConnectionState6.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/ConnectionState15.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/ConnectionState17.h"
#include "Fesl/ConnectionState18.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/NameActivation.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "DirtySDK/Socket.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/StateMachine.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/SystemService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/ErrorContainerReader.h"
#include "Fesl/ListenerList.h"
#include <stdio.h>
#include <intrin.h>
#include "ErrorQueue.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/CountryTableInterface.h"
#include "Fesl/LoginReply.h"
#include "Fesl/SessionNames.h"
#include <new>
#include <stdlib.h>

struct FeslEvent
{
    int type;
    int createFlags;
    char send;
    char flag9;
};

// The activation record 0x00433B10 passes to handler 0x12 (the error state).
struct ErrorStateActivation
{
    int a, b, c, d;
    char e;
};

int FUN_0041E7E0(int, int, int);
struct AccountErrorField
{
    char *name;
    int value;
};

// ErrorQueue::FUN_00420FF0 receives the six-word callback by value; ErrorQueue.h spells those words as six
// parameters, which share the by-value layout.
typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, void *context);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

using namespace Fesl;

// Folded with vf50 at 0x004322B0.
void ConnectionStateHandler::vf54()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->ReenterState();
}

namespace Fesl
{
__forceinline StateHandler::~StateHandler()
{
}

// The states holding a record release it.
__forceinline ConnectionState12::~ConnectionState12()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

__forceinline ConnectionState13::~ConnectionState13()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// The record's strings are released inline here (the out-of-line copy is 0x004323B0).
__forceinline NameRequest::~NameRequest()
{
    SetStrings(0, 0);
}

typedef void (ConnectionListener::*ListenerStatus3)(int, int, int);

// The header declares the DirtySDK entry point without the (unused) parameter its callers push.

// The session settings' status, read once.
static __forceinline unsigned LoadStatus(const int *status)
{
    return *(volatile unsigned *)status;
}

static __forceinline ListenerList *ActiveListeners(ConnectionStateMachine *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}
} // namespace Fesl

// Starts an outbound transaction or reports an error.
// From src/ThirdParty_Fesl/0x004305B0_FUN_004305B0.cpp
// FUNCTION: 0x004305B0
void TransactorImpl::SendWithCallback(Fesl::TxnPacket *request, const Fesl::MemberCallback &callback, void *context,
                                      unsigned timeout)
{
    if (!callback.dispatch && !callback.storage.words[0])
    {
        Send(request);
        return;
    }
    QueueCallback queue = reinterpret_cast<QueueCallback>(&ErrorQueue::FUN_00420FF0);
    if (request->GetStatusValue())
    {
        (errors.*queue)(-103, callback, context);
        return;
    }
    int version = request->GetUnk28();
    if (version != stateNotifier->GetValue())
    {
        (errors.*queue)(-105, callback, context);
        return;
    }
    Fesl::PendingTransaction *transaction = FUN_0042FC80();
    FUN_004209F0(transaction, timeout);
    transaction->callback = callback;
    transaction->context = context;
    transaction->state = 1;
    transactionTransport->vf04(request, transaction->id);
    request->SetUnk24(transaction->id);
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    transaction->debugError = Fesl::FUN_00425C00()->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!transaction->debugError ? FUN_0042FB90(request, "->N") : (++submittedTransactionCount, 0))
        (errors.*queue)(-111, callback, context);
}

// From src/ThirdParty_Fesl/0x00431AA0_FUN_00431AA0.cpp
// FUNCTION: 0x00431AA0
void ConnectionStateMachine::EnterState(unsigned key, const void *arg)
{
    StateMachine::EnterState(key, arg);
}

// From src/ThirdParty_Fesl/0x00431AB0_FUN_00431AB0.cpp
// FUNCTION: 0x00431AB0
void ConnectionStateMachine::ReenterState()
{
    int list[10] = {7, 8, 9, 10, 11, 12, 13, 14, 15, -1};
    for (int i = 0; list[i] != -1; i++)
    {
        if (activeHandler->key == list[i])
        {
            if (session->settings.mode == 1)
            {
                EnterState(0x10, 0);
                return;
            }
            EnterState(0x12, 0);
            return;
        }
    }
}

// From src/ThirdParty_Fesl/0x00431C20_FUN_00431C20.cpp
// FUNCTION: 0x00431C20
bool Fesl::CountryTable::vf0C(const char *code, int day, int month, int year)
{
    Entry *entry = FindByCode(code);
    if (!entry)
        return false;
    int threshold = entry->minimumAge2;
    FeslDateTime *date = FUN_0041E260()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

// The header declares the DirtySDK entry point without the (unused) parameters its callers push.
typedef unsigned(__cdecl *NetConnConnectCall)(int, int, int);

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00431C80_FUN_00431C80.cpp
// FUNCTION: 0x00431C80
void ConnectionState1::OnActivate(const void *arg)
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeServices();
    dispatcher->EnterState(3, arg);
}

// From src/ThirdParty_Fesl/0x00431CB0_FUN_00431CB0.cpp
// FUNCTION: 0x00431CB0
void ConnectionState2::OnActivate(const void *)
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeServices();
    dispatcher->EnterState(4, 0);
}

// FUNCTION: 0x00431CE0
void ConnectionState6::OnActivate(const void *arg)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 2;
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    ConnectionStateListener *listener = machine;
    TransactorImpl *connection = static_cast<ConnectionStateMachine *>(dispatcher)->hub->feslTransactor;
    connection->stateNotifier->AddListener(listener, connection);
    static_cast<ConnectionStateMachine *>(dispatcher)->hub->ConnectFesl();
}

// From src/ThirdParty_Fesl/0x00431D30_FUN_00431D30.cpp
// Calls the global interface, then sends values 7 and 0 to the interface at
// offset 4.
// FUNCTION: 0x00431D30
void Fesl::ConnectionState6::vf20()
{
    DAT_00C1DA20->vf38();
    dispatcher->EnterState(7, 0);
}

// From src/ThirdParty_Fesl/0x00431D60_FUN_00431D60.cpp
// FUNCTION: 0x00431D60
void ConnectionState7::vf10()
{
    dispatcher->EnterState(9, 0);
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00431D70_FUN_00431D70.cpp
// FUNCTION: 0x00431D70
Fesl::CountryActivation &Fesl::CountryActivation::operator=(const CountryActivation &other)
{
    type = other.type;
    data = other.data;
    mode = other.mode;
    countryCode[0] = other.countryCode[0];
    countryCode[1] = other.countryCode[1];
    countryCode[2] = other.countryCode[2];
    countryCode[3] = other.countryCode[3];
    optInFlag = other.optInFlag;
    countryFlags = other.countryFlags;
    return *this;
}

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00431DF0_FUN_00431DF0.cpp
// FUNCTION: 0x00431DF0
void Fesl::ConnectionState10::OnDeactivate(unsigned nextKey)
{
    ConnectionSession *session = static_cast<ConnectionStateMachine *>(dispatcher)->session;
    if (session->termsOfService != 0)
    {
        Allocator::GetInstance()->vf08_Free(session->termsOfService, 0);
        session->termsOfService = 0;
    }
}

// From src/ThirdParty_Fesl/0x00431E30_FUN_00431E30.cpp
// FUNCTION: 0x00431E30
void ConnectionState8::vf50()
{
    dispatcher->EnterState(7, 0);
}

// From src/ThirdParty_Fesl/0x00431E40_FUN_00431E40.cpp
// FUNCTION: 0x00431E40
void ConnectionState13::vf50()
{
    dispatcher->EnterState(0xc, 0);
}

// Handler 14: once the theater connection exists, listens for its state and starts the lookup; otherwise waits.
// From src/ThirdParty_Fesl/0x00431E50_FUN_00431E50.cpp
// FUNCTION: 0x00431E50
void ConnectionState14::OnActivate(const void *arg)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    owner->connectionState = 4;
    if (hub->managers[3])
    {
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->AddListener(this, transactor);
        hub->StartTheaterLookup();
        pending = false;
    }
    else
        pending = true;
}

// From src/ThirdParty_Fesl/0x00431EA0_FUN_00431EA0.cpp
// FUNCTION: 0x00431EA0
void ConnectionState14::vf0C()
{
    if (pending)
    {
        dispatcher->EnterState(15, 0);
    }
}

// From src/ThirdParty_Fesl/0x00431EC0_FUN_00431EC0.cpp
// FUNCTION: 0x00431EC0
void Fesl::ConnectionState17::vf18()
{
    dispatcher->EnterState(4, 0);
}

// From src/ThirdParty_Fesl/0x00431ED0_FUN_00431ED0.cpp
// FUNCTION: 0x00431ED0
void Fesl::ConnectionState16::vf1C()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->authBypassed = true;
    dispatcher->EnterState(7, 0);
}

// From src/ThirdParty_Fesl/0x00431EF0_FUN_00431EF0.cpp
// FUNCTION: 0x00431EF0
void Fesl::ConnectionState0::vf14()
{
    dispatcher->EnterState(1, 0);
}

// From src/ThirdParty_Fesl/0x00431F00_FUN_00431F00.cpp
// FUNCTION: 0x00431F00
void Fesl::ConnectionState0::vf18()
{
    dispatcher->EnterState(2, 0);
}

// Starts DirtySDK networking unless the dispatcher keeps it up (flag bit 0) or NetConn is already open.
// From src/ThirdParty_Fesl/0x00431F10_FUN_00431F10.cpp
// FUNCTION: 0x00431F10
int DefaultConnectionManager::vf36()
{
    if ((dispatcher->flags12C & 1) == 0)
    {
        if (DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0) == 0)
        {
            return DirtySDK::NetConnStartup(0);
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431F70_FUN_00431F70.cpp
// FUNCTION: 0x00431F70
void Fesl::ConnectionState4::OnActivate(const void *arg)
{
    if (static_cast<ConnectionStateMachine *>(dispatcher)->connectionState != 5)
        DirtySDK::NetConnConnect(0, 0, 0);
    dispatcher->EnterState(5, 0);
}
} // namespace Fesl

// Invokes the callback with its receiver adjusted by the stored offset.
// From src/ThirdParty_Fesl/0x00431FA0_FUN_00431FA0.cpp
// FUNCTION: 0x00431FA0
void __cdecl Fesl::FUN_00431FA0(MemberCallback *volatile callback, volatile int status, volatile int value)
{
    MemberCallback *data = callback;
    int b = value;
    int a = status;
    data->storage.method(static_cast<char *>(data->receiver) + data->storage.words[1], a, b);
}

// Copies a bounded string, or empties the field when there is none. The constructor selects each destination
// through the null test, as the original did.
static __forceinline void CopyText(char *destination, const char *source, unsigned size)
{
    if (source)
        strncpy(destination, source, size);
    else
        *destination = 0;
}

// From src/ThirdParty_Fesl/0x004320C0_FUN_004320C0.cpp
// FUNCTION: 0x004320C0
Fesl::LoginCredentials::LoginCredentials(const char *a, const char *b, const char *c, char flag)
{
    type = 2;
    CopyText(a ? text04 : text04, a, sizeof(text04));
    CopyText(b ? text84 : text84, b, sizeof(text84));
    CopyText(c ? textA4 : textA4, c, sizeof(textA4));
    encrypted = flag;
}

// From src/ThirdParty_Fesl/0x00432150_FUN_00432150.cpp
// FUNCTION: 0x00432150
Fesl::LoginActivation::LoginActivation(const char *a, const char *b, const char *c, char flag) : type(3)
{
    data = LoginCredentials(a, b, c, flag);
}

namespace Fesl
{

// The handlers' default slots 20 and 21: the dispatcher re-enters its post-login state.
// FUNCTION: 0x004322B0
void ConnectionStateHandler::vf50()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->ReenterState();
}

// Constructing the states emits their scalar deleting destructors here (the 0x10-byte states share 0x004322C0,
// the 0x14-byte ones 0x00432DF0).
// FUNCTION: 0x004322C0 Fesl::ConnectionState0::`scalar deleting destructor'
// FUNCTION: 0x00432DF0 Fesl::ConnectionState3::`scalar deleting destructor'
// FUNCTION: 0x00432860 Fesl::ConnectionState7::`scalar deleting destructor'
// FUNCTION: 0x00432890 Fesl::ConnectionState8::`scalar deleting destructor'
// FUNCTION: 0x00432B50 Fesl::ConnectionState11::`scalar deleting destructor'
// FUNCTION: 0x004337B0 Fesl::ConnectionState12::`scalar deleting destructor'
// FUNCTION: 0x00433490 Fesl::ConnectionState13::`scalar deleting destructor'
// FUNCTION: 0x00432CA0 Fesl::ConnectionState14::`scalar deleting destructor'
// FUNCTION: 0x00432CE0 Fesl::ConnectionState16::`scalar deleting destructor'
// FUNCTION: 0x00432D50 Fesl::ConnectionState18::`scalar deleting destructor'
} // namespace Fesl

// From src/ThirdParty_Fesl/0x004326A0_FUN_004326A0.cpp
// Frees the existing buffer and allocates a replacement for a positive size.
// FUNCTION: 0x004326A0
char *Fesl::ConnectionSession::AllocTermsOfService(int size)
{
    if (termsOfService)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(termsOfService, 0);
        termsOfService = 0;
    }
    if (size > 0)
        termsOfService = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 0));
    return termsOfService;
}

// Reports the error and tells the listeners which step failed.
// From src/ThirdParty_Fesl/0x00432700_FUN_00432700.cpp
// FUNCTION: 0x00432700
void ConnectionStateMachine::NotifyOperationError(int op, int error)
{
    if (error == 0xa0 || error == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, error);
    if (op == 2)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::OnDisconnected, error);
        return;
    }
    if (op == 3)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::vf18, error);
        return;
    }
    if (op == 4)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::OnConnectionLost, error);
        return;
    }
    if (op == 5)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::OnTermsOfServiceError, error);
        return;
    }
    if (op == 6)
    {
        (overrideListeners ? overrideListeners : &listeners)
            ->Notify3(static_cast<ListenerStatus3>(&ConnectionListener::OnLoginFailed), error, 0, 0);
        return;
    }
    if (op == 7)
    {
        (overrideListeners ? overrideListeners : &listeners)
            ->Notify3(static_cast<ListenerStatus3>(&ConnectionListener::OnAuthFailed), error, 0, 0);
        return;
    }
    if (op == 8)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::OnPersonaListFailed, error);
        return;
    }
    if (op == 9)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::OnLoginError, error);
        return;
    }
    if (op == 10)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->Notify1(&ConnectionListener::vf34, error);
    }
}

namespace Fesl
{

// FUNCTION: 0x004328C0
void ConnectionState9::vf28(const char *countryCode)
{
    AccountInfo *account = static_cast<ConnectionStateMachine *>(dispatcher)->session->account;
    char *country = account->country;
    if (!countryCode)
        *country = 0;
    else
        strncpy(country, countryCode, 4);
    CountryTable *countries = static_cast<ConnectionStateMachine *>(dispatcher)->session->countries;
    for (unsigned i = 0; i < countries->GetCount(); ++i)
    {
        CountryTableInterface::Entry *entry = countries->GetAt(i);
        if (strcmp(countryCode, entry->code) == 0)
        {
            account->flag33C = static_cast<char>(entry->defaultOptIn);
            break;
        }
    }
    CountryActivation record(1, countryCode);
    dispatcher->EnterState(10, &record);
}

// From src/ThirdParty_Fesl/0x00432A00_FUN_00432A00.cpp
// FUNCTION: 0x00432A00
ConnectionState10::ConnectionState10(StateMachine *owner) : ConnectionStateHandler(owner)
{
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00432A90_FUN_00432A90.cpp
// Dispatches an event or invokes the virtual handler based on the argument and
// state.
// FUNCTION: 0x00432A90
void Fesl::ConnectionState10::vf2C(bool value)
{
    if (value)
    {
        if (record.mode == 1)
        {
            FeslEvent event;
            event.createFlags = 0;
            event.send = 0;
            event.flag9 = 0;
            event.type = 5;
            dispatcher->EnterState(11, &event);
        }
        else
        {
            dispatcher->EnterState(7, &record.data);
        }
    }
    else
    {
        vf50();
    }
}

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00432B80_FUN_00432B80.cpp
// Clears the pending account text, enters the error state, or enters state 7.
// FUNCTION: 0x00432B80
void ConnectionState11::vf50()
{
    if (clearText)
    {
        strncpy(static_cast<ConnectionStateMachine *>(dispatcher)->session->account->textA0, "", 128);
        clearText = 0;
        vf4C();
    }
    else if (reportError)
    {
        ConnectionState18::Activation r;
        r.action = error;
        r.type = 0;
        r.operation = 0;
        r.errorCode = 0;
        r.reopenFlag = 1;
        dispatcher->EnterState(0x12, &r);
    }
    else
    {
        dispatcher->EnterState(7, 0);
    }
}
} // namespace Fesl

// Tells the listeners about the session's account: slot 19 when the text is to be cleared, else slot 18.
// From src/ThirdParty_Fesl/0x00432C10_FUN_00432C10.cpp
// FUNCTION: 0x00432C10
void ConnectionState11::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    int account = reinterpret_cast<int>(owner->session->account);
    if (clearText != 0)
    {
        ActiveListeners(owner)->Notify1(&ConnectionListener::vf4C, account);
    }
    else
    {
        ActiveListeners(owner)->Notify1(&ConnectionListener::OnAccountCreated, account);
    }
}

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00432C50_FUN_00432C50.cpp
// Tells the connection listeners about the persona list.
// FUNCTION: 0x00432C50
void ConnectionState12::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    void *personas = owner->session->list08;
    ListenerList *targets = owner->overrideListeners;
    if (targets == 0)
    {
        targets = &owner->listeners;
    }
    targets->Notify1(&ConnectionListener::OnPersonaListReceived, personas);
}
} // namespace Fesl

// Passes the session's first string list and the record to the listeners (slot 23).
// From src/ThirdParty_Fesl/0x00432C70_FUN_00432C70.cpp
// FUNCTION: 0x00432C70
void ConnectionState13::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    void *list = owner->session->list04;
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)
        ->Notify2(&ConnectionListener::OnPersonaNameSuggested, list, static_cast<void *>(record));
}

namespace Fesl
{

// FUNCTION: 0x00432D10
void ConnectionState16::OnActivate(const void *value)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 3;
    pending = true;
    const Activation *activation = static_cast<const Activation *>(value);
    const Activation *a = activation ? (activation->type == 1 ? activation : 0) : 0;
    if (activation)
        reason = a->reason;
    else
        reason = 0;
}

// From src/ThirdParty_Fesl/0x00432D80_FUN_00432D80.cpp
// Copies a type-0 activation or clears the record.
// FUNCTION: 0x00432D80
void ConnectionState18::OnActivate(const void *value)
{
    const Activation *p = static_cast<const Activation *>(value);
    if (p)
    {
        const Activation *src = (const Activation *)(~((p->type != 0) ? ~0u : 0u) & (unsigned)p);
        activation = *src;
    }
    else
    {
        Activation temp;
        activation = temp;
    }
    active = 1;
}

// Creates the connection states and registers each with the dispatcher under its key.
// FUNCTION: 0x00432E20
void DefaultConnectionManager::RegisterStates()
{
    StateMachine *machine = dispatcher;
    machine->RegisterHandler(0, new ConnectionState0(machine));
    machine->RegisterHandler(1, new ConnectionState1(machine));
    machine->RegisterHandler(2, new ConnectionState2(machine));
    machine->RegisterHandler(3, new ConnectionState3(machine));
    machine->RegisterHandler(4, new ConnectionState4(machine));
    machine->RegisterHandler(6, new ConnectionState6(machine));
    machine->RegisterHandler(5, new ConnectionState5(machine));
    machine->RegisterHandler(7, new ConnectionState7(machine));
    machine->RegisterHandler(8, new ConnectionState8(machine));
    machine->RegisterHandler(9, new ConnectionState9(machine));
    machine->RegisterHandler(10, new ConnectionState10(machine));
    machine->RegisterHandler(11, new ConnectionState11(machine));
    machine->RegisterHandler(12, new ConnectionState12(machine));
    machine->RegisterHandler(13, new ConnectionState13(machine));
    machine->RegisterHandler(14, new ConnectionState14(machine));
    machine->RegisterHandler(15, new ConnectionState15(machine));
    machine->RegisterHandler(17, new ConnectionState17(machine));
    machine->RegisterHandler(16, new ConnectionState16(machine));
    machine->RegisterHandler(18, new ConnectionState18(machine));
}
} // namespace Fesl

// FUNCTION: 0x00433370
int Fesl::ConnectionStateMachine::StartSession()
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeInitTimeServices();
    ListenerList *list = DAT_00C1DA20->GetStateListeners();
    list->Notify(&ConnectionLifecycleListener::vf04);
    for (unsigned i = 0; i < list->GetCount(); ++i)
    {
        ConnectionLifecycleListener *listener = static_cast<ConnectionLifecycleListener *>(list->entries.first[i]);
        if (listener->vf24() == 5)
            return listener->vf2C();
    }
    EnterState(0, 0);
    return 0;
}

namespace Fesl
{

// FUNCTION: 0x00433400
void ConnectionState7::vf4C()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(&ConnectionListener::OnConnected);
}

// FUNCTION: 0x00433420
void ConnectionState8::OnActivate(const void *value)
{
    const LoginActivation *activation = static_cast<const LoginActivation *>(value);
    data = (activation ? (activation->type == 3 ? activation : 0) : 0)->data;
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(&ConnectionListener::vf50);
}

// Dispatches slot 20 to the active connection listeners.
// FUNCTION: 0x00433470
void Fesl::ConnectionState8::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    ListenerList *listeners = owner->overrideListeners;
    if (!listeners)
        listeners = &owner->listeners;
    listeners->Notify(&ConnectionListener::vf50);
}

// FUNCTION: 0x004334E0
void ConnectionState13::vf44(const NameRequest *source)
{
    if (!pendingRequestId)
    {
        ConnectionState12::Activation activation(1);
        activation.record.CopyFrom(source);
        dispatcher->EnterState(12, &activation);
    }
}

// From src/ThirdParty_Fesl/0x00433580_FUN_00433580.cpp
// FUNCTION: 0x00433580
void ConnectionState15::OnActivate(const void *arg)
{
    DAT_00C1DA20->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf10);
}

// From src/ThirdParty_Fesl/0x004335A0_FUN_004335A0.cpp
// FUNCTION: 0x004335A0
void ConnectionState16::vf0C()
{
    if (pending != 0)
    {
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        ListenerList *target = owner->overrideListeners;
        if (target == 0)
        {
            target = &owner->listeners;
        }
        target->Notify(&ConnectionListener::OnAuthNotReady);
        pending = 0;
    }
}

// FUNCTION: 0x004335D0
void ConnectionState18::vf0C()
{
    if (active && static_cast<ConnectionStateMachine *>(dispatcher)->pendingOps <= 0)
    {
        DAT_00C1DA20->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf18);
        ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
        if (machine->connectionState || machine->networkState)
        {
            DAT_00C1DA20->vf39();
            static_cast<ConnectionStateMachine *>(dispatcher)->hub->DisconnectFesl();
            static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 0;
            static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 0;
        }
        if (!static_cast<ConnectionStateMachine *>(dispatcher)->keepNetworkUp)
            DirtySDK::NetConnDisconnect();
        static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->ShutdownConnectTimeServices();
        if (!activation.action)
        {
            if (!activation.operation)
                static_cast<ConnectionStateMachine *>(dispatcher)
                    ->GetListeners()
                    ->Notify(&ConnectionListener::OnConnectionClosed);
            else
                static_cast<ConnectionStateMachine *>(dispatcher)
                    ->NotifyOperationError(activation.operation, activation.errorCode);
        }
        static_cast<ConnectionStateMachine *>(dispatcher)->tosVersion[0] = 0;
        static_cast<ConnectionStateMachine *>(dispatcher)->closing = false;
        Debug::GetInstance()->vf28();
        active = false;
        if (activation.action == 2)
            dispatcher->EnterState(2, 0);
        else if (activation.action == 1)
        {
            Reopen reopen;
            reopen.reopenFlag = activation.reopenFlag;
            reopen.type = 8;
            dispatcher->EnterState(1, &reopen);
        }
    }
}
} // namespace Fesl

// Copies a record's text, flag and strings into a type-7 record.
// From src/ThirdParty_Fesl/0x00433760_FUN_00433760.cpp
// FUNCTION: 0x00433760
NameActivation::NameActivation(const NameRequest *source) : type(7), record(source)
{
}

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00433870_FUN_00433870.cpp
// Frees the session's country entries.
// FUNCTION: 0x00433870
void ConnectionState9::OnDeactivate(unsigned)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->session->countries->Clear();
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00433B10_FUN_00433B10.cpp
// Records an error and notifies the receiver.
// FUNCTION: 0x00433B10
using namespace Fesl;
void Fesl::ConnectionStateMachine::ReportError(int error, int severity, int category, const char *message)
{
    if (!closing)
    {
        closing = true;
        SystemService *system = DAT_00C1D9E4->GetService6();
        if (system)
        {
            int bufferStorage[64];
            char *buffer = (char *)bufferStorage;
            buffer[0] = 0;
            memset(buffer + 1, 0, 255);
            TxnPacket request(buffer, 256);
            int textStorage[32];
            char *text = (char *)textStorage;
            if (!*message)
            {
                text[0] = 0;
                memset(text + 1, 0, 127);
                sprintf(text, "ErrType=%d ErrCode=%d", severity, error);
                system->Goodbye(&request, category, text);
            }
            else
                system->Goodbye(&request, category, message);
            system->vf00()->Send(&request);
        }
        ErrorStateActivation event;
        event.c = error;
        text84First = 0;
        event.a = 0;
        event.b = severity;
        event.d = 0;
        event.e = 0;
        EnterState(0x12, &event);
        session->Reset();
        authBypassed = 0;
    }
}

// From src/ThirdParty_Fesl/0x00433C50_FUN_00433C50.cpp
// Handles connection state notifications and reports connection errors.
// FUNCTION: 0x00433C50
void Fesl::ConnectionStateMachine::OnStateChange(int state, TransactorImpl *connection, int *error)
{
    if (state != 0)
    {
        if (state == 4 && connection == hub->feslTransactor)
        {
            transportConnected = true;
            activeHandler->vf20();
        }
        return;
    }
    if (closing)
        return;
    if (error)
    {
        int e = *error;
        if (e == -205)
            return;
        int severity = 4;
        if (e == -201 || e == -203 || e == -202)
            severity = 2;
        if (connection == hub->feslTransactor)
            Fesl::Debug::GetInstance()->Write("FeslConn broken\n");
        else if (connection == hub->theaterTransactor)
            Fesl::Debug::GetInstance()->Write("TheaterConn broken\n");
        ReportError(e, severity, 5, "");
    }
    else
    {
        ReportError(-205, 4, 5, "");
    }
}

namespace Fesl
{

// FUNCTION: 0x00433D40
void ConnectionState12::OnDeactivate(unsigned nextKey)
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
        record = 0;
    }
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list08->Clear();
}

// FUNCTION: 0x00433D90
void ConnectionState13::OnDeactivate(unsigned nextKey)
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
        record = 0;
    }
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list04->Clear();
}

// States 9, 12 and 18 share these bodies with states 8 and 0 (0x00431E30, 0x00431EF0, 0x00431F00).
void ConnectionState9::vf50()
{
    dispatcher->EnterState(7, 0);
}

void ConnectionState12::vf50()
{
    dispatcher->EnterState(7, 0);
}

void ConnectionState18::vf14()
{
    dispatcher->EnterState(1, 0);
}

void ConnectionState18::vf18()
{
    dispatcher->EnterState(2, 0);
}
} // namespace Fesl

// Ends the session when one is active, then tells the state listeners (slot 7) and resets the title's subobject.
// From src/ThirdParty_Fesl/0x00433EC0_FUN_00433EC0.cpp
// FUNCTION: 0x00433EC0
void ConnectionStateMachine::EndSession()
{
    if (activeHandler && (connectionState || networkState))
    {
        ReportError(0, 0, 5, "");
        ConnectionStateHandler *handler = activeHandler;
        if (handler)
            handler->vf0C();
    }
    DAT_00C1DA20->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf1C);
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->ShutdownInitTimeServices();
}

// Sends a state message through the dispatcher unless it is busy.
// From src/ThirdParty_Fesl/0x00433F20_FUN_00433F20.cpp
// FUNCTION: 0x00433F20
bool ConnectionStateHandler::FUN_00433F20(int status)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    unsigned st = LoadStatus(&owner->session->settings.mode);
    if ((st == 0 || st == 1) && owner->authBypassed == 0)
    {
        if (st == 1)
        {
            struct
            {
                unsigned type;
                int value;
            } m;
            m.type = st;
            m.value = status;
            owner->EnterState(0x10, &m);
            return true;
        }
        owner->ReportError(-220, 2, 5, "");
        return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00433F90_FUN_00433F90.cpp
// Reads fields, reports a result, and frees the copied field names.
// FUNCTION: 0x00433F90
int Fesl::ConnectionStateHandler::CompleteLogin(Fesl::TxnPacket *input)
{
    int count;
    int value;
    ErrorContainerReader fields(input);
    count = 0;
    value = 0;
    struct Buffer
    {
        int data[32];
    } buffer;
    char *name = (char *)&buffer;
    char *names[32];
    AccountErrorField pairs[32];
    while (fields.ReadNext(name, &value, 128))
    {
        int length = strlen(name);
        char *copy = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(length + 1, 2);
        names[count] = copy;
        {
            char *src = name;
            char *dst = copy;
            char c;
            do
            {
                c = *src++;
                *dst++ = c;
            } while (c);
        }
        pairs[count].name = copy;
        pairs[count].value = value;
        if (++count >= 32)
            break;
    }
    unsigned code = input->GetStatus();
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    Fesl::ConnectionStateMachine *machine = static_cast<Fesl::ConnectionStateMachine *>(dispatcher);
    Fesl::ListenerList *target = machine->overrideListeners ? machine->overrideListeners : &machine->listeners;
    target->Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&Fesl::ConnectionListener::OnAuthFailed),
                    input->GetStatus(), count, reinterpret_cast<int>(pairs));
    for (int i = 0; i < count; ++i)
        Fesl::Allocator::GetInstance()->vf08_Free(names[i], 2);
    return 0x15;
}

namespace Fesl
{

// Handler 14's state listener: a failed theater connection reports the error; once the connection the hub uses is
// up (status 3), the dispatcher takes over listening to it.
// From src/ThirdParty_Fesl/0x00434AF0_FUN_00434AF0.cpp
// FUNCTION: 0x00434AF0
void Fesl::ConnectionState14::OnStateChange(int value, TransactorImpl *connection, int *error)
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!value)
    {
        int code = -201;
        if (error)
            code = *error;
        static_cast<ConnectionStateMachine *>(dispatcher)->ReportError(code, 2, 5, "");
    }
    else if (value == 3 && hub->theaterTransactor == connection)
    {
        pending = true;
        hub->theaterTransactor->stateNotifier->RemoveListener(this);
        ConnectionStateListener *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->AddListener(owner, transactor);
    }
}

// FUNCTION: 0x00434D60 Fesl::DefaultConnectionManager::`scalar deleting destructor'

// FUNCTION: 0x00434DE0
void ConnectionState3::vf0C()
{
    if (connected)
    {
        int status = DirtySDK::NetConnStatus(0x636f6e6e, 0, 0, 0);
        if (status == 0x2b6f6e6c)
        {
            dispatcher->EnterState(6, 0);
            return;
        }
        if ((status & 0xff000000) == 0x2d000000)
        {
            static_cast<ConnectionStateMachine *>(dispatcher)->ReportError(-201, 2, 5, "");
            connected = false;
        }
    }
}

// FUNCTION: 0x00434FD0
void DefaultConnectionManager::FUN_00434FD0()
{
    if (DAT_00C1DA20)
    {
        ConnectionStateMachine *dispatcher = static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->dispatcher;
        if (dispatcher)
            dispatcher->EndSession();
        DAT_00C1DA20->vf37();
        delete DAT_00C1DA20;
        DAT_00C1DA20 = 0;
        delete dispatcher;
        NullLogger::GetInstance()->vf20();
    }
}

// From src/ThirdParty_Fesl/0x00435610_FUN_00435610.cpp
// FUNCTION: 0x00435610
void Fesl::ConnectionState10::vf4C()
{
    FUN_00435560(record.countryCode);
}

// FUNCTION: 0x00435AA0
int DefaultConnectionManager::FUN_00435AA0(::ServiceHubImpl *hub, unsigned flags)
{
    int result = 0;
    if (!DAT_00C1DA20)
    {
        DAT_00C1DA20 = new DefaultConnectionManager(new ConnectionStateMachine(hub, flags));
        if (DAT_00C1DA20)
        {
            DAT_00C1DA20->RegisterStates();
            static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->listeners.extraEntry =
                NullLogger::GetInstance()->vf30();
            result = static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->dispatcher->StartSession();
            if (!result)
            {
                if (DAT_00C1DA20->vf36() < 0)
                    result = -0x73;
                else
                {
                    TitleParametersImpl *parameters = DAT_00C1DA08;
                    if (static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters())->lookup.address !=
                        0)
                    {
                        FrameworkParametersImpl *fp =
                            static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters());
                        DirtySDK::SocketControl(0, 'ladr', fp->lookup.address, 0, 0);
                    }
                    DAT_00C1DA08->Dump("Logging TitleParameters.");
                    TelemetryManagerImpl *telemetry = static_cast<TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
                    if (telemetry)
                        telemetry->ReportSystemInfo();
                }
            }
            if (result != 0)
                FUN_00434FD0();
        }
    }
    NullLogger::GetInstance()->vf1C(result);
    return result;
}

// FUNCTION: 0x00435DE0
void ConnectionState7::OnActivate(const void *value)
{
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    pendingRequestId = 0;
    SessionSettings *settings = &machine->session->settings;
    if (!machine->authBypassed)
    {
        if (settings->names.text[0])
        {
            FUN_00435360(0, 0, settings->names.text, 1, machine->tosVersion[0] ? machine->tosVersion : 0);
            return;
        }
        if (settings->mode == 0 || settings->mode == 1)
        {
            FUN_00433F20(-220);
            return;
        }
    }
    const LoginCredentials *login = static_cast<const LoginCredentials *>(value);
    if (!login)
    {
        machine->GetListeners()->Notify(&ConnectionListener::OnConnected);
        return;
    }
    login = login->type == 2 ? login : 0;
    FUN_00435360(login->text04, login->text84, login->textA4, login->encrypted,
                 machine->tosVersion[0] ? machine->tosVersion : 0);
}

// FUNCTION: 0x00435EA0
void ConnectionState7::vf38(const char *nuid, const char *password, const char *info, char encrypted)
{
    FUN_00435360(nuid, password, info, encrypted, 0);
}

// The account's destructor is inline here (its out-of-line copy is 0x004314E0).
__forceinline AccountInfo::~AccountInfo()
{
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00435FE0_FUN_00435FE0.cpp
// Filters an optional object pointer, copies it into the embedded CountryActivation,
// then updates the trailing data.
// FUNCTION: 0x00435FE0
void Fesl::ConnectionState10::OnActivate(const void *param)
{
    const CountryActivation *src = static_cast<const CountryActivation *>(param);
    CountryActivation *value;
    if (src != 0)
    {
        unsigned p = (unsigned)src;
        value = (CountryActivation *)(p & ((src->type != 4) - 1));
    }
    else
    {
        value = (CountryActivation *)0;
    }
    record = *value;
    FUN_00435560(record.countryCode);
}

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00436140_FUN_00436140.cpp
// FUNCTION: 0x00436140
void Fesl::ConnectionState12::vf44(const NameRequest *source)
{
    if (recordTransaction == 0)
    {
        return FUN_00435730(source);
    }
}

// From src/ThirdParty_Fesl/0x00436150_FUN_00436150.cpp
// FUNCTION: 0x00436150
void Fesl::ConnectionState12::vf40(const char *text)
{
    FUN_00435840(text);
}

// From src/ThirdParty_Fesl/0x00436370_FUN_00436370.cpp
// FUNCTION: 0x00436370
void Fesl::ConnectionState9::vf4C()
{
    FUN_004362D0();
}

// From src/ThirdParty_Fesl/0x00436400_FUN_00436400.cpp
// FUNCTION: 0x00436400
void Fesl::ConnectionState11::vf34(int account, int flag)
{
    FUN_00436020(reinterpret_cast<const AccountInfo *>(account), flag);
}

// FUNCTION: 0x00436800
void ConnectionState9::OnActivate(const void *value)
{
    ConnectionSession *session = static_cast<ConnectionStateMachine *>(dispatcher)->session;
    *session->account = AccountInfo();
    FUN_004362D0();
}
} // namespace Fesl
