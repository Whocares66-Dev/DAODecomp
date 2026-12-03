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

// From src/ThirdParty_Fesl/0x00431C80_FUN_00431C80.cpp
// FUNCTION: 0x00431C80
void ConnectionState1::OnActivate(int arg)
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeServices();
    dispatcher->EnterState(3, arg);
}

// From src/ThirdParty_Fesl/0x00431CB0_FUN_00431CB0.cpp
// FUNCTION: 0x00431CB0
void ConnectionState2::OnActivate(int)
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeServices();
    dispatcher->EnterState(4, 0);
}

// FUNCTION: 0x00431CE0
void ConnectionState6::OnActivate(int arg)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 2;
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    ConnectionStateListener *listener = machine;
    TransactorImpl *connection = static_cast<ConnectionStateMachine *>(dispatcher)->hub->feslTransactor;
    connection->stateNotifier->FUN_00423550(listener, connection);
    static_cast<ConnectionStateMachine *>(dispatcher)->hub->FUN_00428940();
}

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
        dispatcher->EnterState(0x12, (int)&r);
    }
    else
    {
        dispatcher->EnterState(7, 0);
    }
}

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
    targets->FUN_00438090(&ConnectionListener::OnPersonaListReceived, personas);
}

// NONMATCHING: 17 bytes differ; the dispatcher and the argument swap eax/edx
// FUNCTION: 0x00432D10
void ConnectionState16::OnActivate(int value)
{
    const Activation *activation = reinterpret_cast<const Activation *>(value);
    if (activation)
    {
        static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 3;
        pending = true;
        reason = (activation->type == 1 ? activation : 0)->reason;
    }
    else
    {
        static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 3;
        pending = true;
        reason = 0;
    }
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
        dispatcher->EnterState(12, reinterpret_cast<int>(&activation));
    }
}

// From src/ThirdParty_Fesl/0x00433870_FUN_00433870.cpp
// Frees the session's country entries.
// FUNCTION: 0x00433870
void ConnectionState9::OnDeactivate(unsigned)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->session->countries->FUN_00433800();
}

// FUNCTION: 0x00433D40
void ConnectionState12::OnDeactivate(unsigned nextKey)
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
        record = 0;
    }
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list08->FUN_00433890();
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
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list04->FUN_00433890();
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

// FUNCTION: 0x00433400
void ConnectionState7::vf4C()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(&ConnectionListener::OnConnected);
}

// FUNCTION: 0x00433420
void ConnectionState8::OnActivate(int value)
{
    const LoginActivation *activation = reinterpret_cast<const LoginActivation *>(value);
    data = (activation ? (activation->type == 3 ? activation : 0) : 0)->data;
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(&ConnectionListener::vf50);
}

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
        hub->theaterTransactor->stateNotifier->FUN_00423580(this);
        ConnectionStateListener *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->FUN_00423550(owner, transactor);
    }
}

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

// FUNCTION: 0x00435EA0
void ConnectionState7::vf38(const char *nuid, const char *password, const char *info, char encrypted)
{
    FUN_00435360(nuid, password, info, encrypted, 0);
}

// The account's destructor is inline here (its out-of-line copy is 0x004314E0).
__forceinline AccountInfo::~AccountInfo()
{
}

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
void ConnectionState9::OnActivate(int value)
{
    ConnectionSession *session = static_cast<ConnectionStateMachine *>(dispatcher)->session;
    *session->account = AccountInfo();
    FUN_004362D0();
}

// From src/ThirdParty_Fesl/0x00435610_FUN_00435610.cpp
// FUNCTION: 0x00435610
void Fesl::ConnectionState10::vf4C()
{
    FUN_00435560(record.countryCode);
}

// FUNCTION: 0x00435DE0
void ConnectionState7::OnActivate(int value)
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
    const LoginCredentials *login = reinterpret_cast<const LoginCredentials *>(value);
    if (!login)
    {
        machine->GetListeners()->Notify(&ConnectionListener::OnConnected);
        return;
    }
    login = login->type == 2 ? login : 0;
    FUN_00435360(login->text04, login->text84, login->textA4, login->encrypted,
                 machine->tosVersion[0] ? machine->tosVersion : 0);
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
void ConnectionState14::OnActivate(int arg)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    owner->connectionState = 4;
    if (hub->managers[3])
    {
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->FUN_00423550(this, transactor);
        hub->FUN_00430210();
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
void Fesl::ConnectionState4::OnActivate(int arg)
{
    if (static_cast<ConnectionStateMachine *>(dispatcher)->connectionState != 5)
        DirtySDK::NetConnConnect(0, 0, 0);
    dispatcher->EnterState(5, 0);
}

// The handlers' default slots 20 and 21: the dispatcher re-enters its post-login state.
// FUNCTION: 0x004322B0
void ConnectionStateHandler::vf50()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->ReenterState();
}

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
    dispatcher->EnterState(10, reinterpret_cast<int>(&record));
}

// From src/ThirdParty_Fesl/0x00433580_FUN_00433580.cpp
// FUNCTION: 0x00433580
void ConnectionState15::OnActivate(int arg)
{
    DAT_00C1DA20->GetStateListeners()->Notify(&FeslUnknown_0041CC70::vf10);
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
        DAT_00C1DA20->GetStateListeners()->Notify(&FeslUnknown_0041CC70::vf18);
        ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
        if (machine->connectionState || machine->networkState)
        {
            DAT_00C1DA20->vf39();
            static_cast<ConnectionStateMachine *>(dispatcher)->hub->FUN_0041E430();
            static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 0;
            static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 0;
        }
        if (!static_cast<ConnectionStateMachine *>(dispatcher)->keepNetworkUp)
            DirtySDK::NetConnDisconnect();
        static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->FUN_0041F620();
        if (!activation.action)
        {
            if (!activation.operation)
                static_cast<ConnectionStateMachine *>(dispatcher)
                    ->GetListeners()
                    ->Notify(&ConnectionListener::OnConnectionClosed);
            else
                static_cast<ConnectionStateMachine *>(dispatcher)
                    ->FUN_00432700(activation.operation, activation.errorCode);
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
            dispatcher->EnterState(1, reinterpret_cast<int>(&reopen));
        }
    }
}

// From src/ThirdParty_Fesl/0x00432D80_FUN_00432D80.cpp
// Copies a type-0 activation or clears the record.
// FUNCTION: 0x00432D80
void ConnectionState18::OnActivate(int value)
{
    const Activation *p = reinterpret_cast<const Activation *>(value);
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

namespace Fesl
{
// FUNCTION: 0x00434FD0
void DefaultConnectionManager::FUN_00434FD0()
{
    if (DAT_00C1DA20)
    {
        ConnectionStateMachine *dispatcher = static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->dispatcher;
        if (dispatcher)
            dispatcher->FUN_00433EC0();
        DAT_00C1DA20->vf37();
        delete DAT_00C1DA20;
        DAT_00C1DA20 = 0;
        delete dispatcher;
        FeslUnknown_0041CB10::GetInstance()->vf20();
    }
}

// FUNCTION: 0x00434D60 Fesl::DefaultConnectionManager::`scalar deleting destructor'

// NONMATCHING: 23 bytes differ; the hub pointer for the telemetry check is loaded into eax (exe: ecx)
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
                FeslUnknown_0041CB10::GetInstance()->vf30();
            result = static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->dispatcher->FUN_00433370();
            if (!result)
            {
                if (DAT_00C1DA20->vf36() < 0)
                    result = -0x73;
                else
                {
                    TitleParametersImpl *parameters = DAT_00C1DA08;
                    if (static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters())->lookup.address)
                    {
                        int address = static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters())
                                          ->lookup.address;
                        DirtySDK::SocketControl(0, 'ladr', address, 0, 0);
                    }
                    DAT_00C1DA08->Dump("Logging TitleParameters.");
                    TelemetryManagerImpl *telemetry = static_cast<TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
                    if (telemetry)
                        telemetry->FUN_00423840();
                }
            }
            if (result != 0)
                FUN_00434FD0();
        }
    }
    FeslUnknown_0041CB10::GetInstance()->vf1C(result);
    return result;
}
} // namespace Fesl
