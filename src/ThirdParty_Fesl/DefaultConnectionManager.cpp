// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/FeslUnknown_00433E60.h"
#include "ServiceHubImpl.h"
#include "Fesl/ConnectionListener.h"
#include "DirtySDK/NetConn.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/FeslUnknown_00431350.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431D70.h"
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

extern Fesl::ConnectionManagerImpl *DAT_00C1DA20;
extern Fesl::TitleParametersImpl *DAT_00C1DA08;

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
        record->FUN_00431710(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

__forceinline ConnectionState13::~ConnectionState13()
{
    if (record)
    {
        record->FUN_00431710(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// The record's strings are released inline here (the out-of-line copy is 0x004323B0).
__forceinline FeslUnknown_00431710::~FeslUnknown_00431710()
{
    FUN_00431710(0, 0);
}

// FUNCTION: 0x00431CE0
void ConnectionState6::OnActivate(int arg)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->unk74 = 2;
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    ConnectionStateListener *listener = machine;
    TransactorImpl *connection = static_cast<ConnectionStateMachine *>(dispatcher)->hub->unkE0;
    connection->unk33C0->FUN_00423550(listener, connection);
    static_cast<ConnectionStateMachine *>(dispatcher)->hub->FUN_00428940();
}

// NONMATCHING: 17 bytes differ; the dispatcher and the argument swap eax/edx
// FUNCTION: 0x00432D10
void ConnectionState16::OnActivate(int value)
{
    const Activation *activation = reinterpret_cast<const Activation *>(value);
    if (activation)
    {
        static_cast<ConnectionStateMachine *>(dispatcher)->unk74 = 3;
        pending = true;
        unk10 = (activation->type == 1 ? activation : 0)->unk04;
    }
    else
    {
        static_cast<ConnectionStateMachine *>(dispatcher)->unk74 = 3;
        pending = true;
        unk10 = 0;
    }
}

// FUNCTION: 0x004334E0
void ConnectionState13::vf44(const FeslUnknown_00431710 *source)
{
    if (!unk14)
    {
        ConnectionState12::Activation activation(1);
        activation.record.CopyFrom(source);
        dispatcher->FUN_0042C430(12, reinterpret_cast<int>(&activation));
    }
}

// FUNCTION: 0x00433D40
void ConnectionState12::OnDeactivate(unsigned nextKey)
{
    if (record)
    {
        record->FUN_00431710(0, 0);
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
        record->FUN_00431710(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
        record = 0;
    }
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list04->FUN_00433890();
}

// States 9, 12 and 18 share these bodies with states 8 and 0 (0x00431E30, 0x00431EF0, 0x00431F00).
void ConnectionState9::vf50()
{
    dispatcher->FUN_0042C430(7, 0);
}

void ConnectionState12::vf50()
{
    dispatcher->FUN_0042C430(7, 0);
}

void ConnectionState18::vf14()
{
    dispatcher->FUN_0042C430(1, 0);
}

void ConnectionState18::vf18()
{
    dispatcher->FUN_0042C430(2, 0);
}

// FUNCTION: 0x00433400
void ConnectionState7::vf4C()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->FUN_00433210(&ConnectionListener::OnConnected);
}

// FUNCTION: 0x00433420
void ConnectionState8::OnActivate(int value)
{
    const Activation *activation = reinterpret_cast<const Activation *>(value);
    data = (activation ? (activation->type == 3 ? activation : 0) : 0)->login;
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->FUN_00433210(&ConnectionListener::vf50);
}

// FUNCTION: 0x00434DE0
void ConnectionState3::vf0C()
{
    if (connected)
    {
        int status = DirtySDK::NetConnStatus(0x636f6e6e, 0, 0, 0);
        if (status == 0x2b6f6e6c)
        {
            dispatcher->FUN_0042C430(6, 0);
            return;
        }
        if ((status & 0xff000000) == 0x2d000000)
        {
            static_cast<ConnectionStateMachine *>(dispatcher)->FUN_00433B10(-201, 2, 5, "");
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
__forceinline FeslUnknown_00431350::~FeslUnknown_00431350()
{
}

// FUNCTION: 0x00436800
void ConnectionState9::OnActivate(int value)
{
    ConnectionSession *session = static_cast<ConnectionStateMachine *>(dispatcher)->session;
    *session->account = FeslUnknown_00431350();
    FUN_004362D0();
}

// FUNCTION: 0x00435DE0
void ConnectionState7::OnActivate(int value)
{
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    unk4B8 = 0;
    FeslUnknown_00432220 *settings = &machine->session->settings;
    if (!machine->unk12A)
    {
        if (settings->names.text[0])
        {
            FUN_00435360(0, 0, settings->names.text, 1, machine->unk104[0] ? machine->unk104 : 0);
            return;
        }
        if (settings->mode == 0 || settings->mode == 1)
        {
            FUN_00433F20(-220);
            return;
        }
    }
    const FeslUnknown_004311F0 *login = reinterpret_cast<const FeslUnknown_004311F0 *>(value);
    if (!login)
    {
        machine->GetListeners()->FUN_00433210(&ConnectionListener::OnConnected);
        return;
    }
    login = login->type == 2 ? login : 0;
    FUN_00435360(login->text04, login->text84, login->textA4, login->unk4A4, machine->unk104[0] ? machine->unk104 : 0);
}

// FUNCTION: 0x004328C0
void ConnectionState9::vf28(const char *countryCode)
{
    FeslUnknown_00431350 *account = static_cast<ConnectionStateMachine *>(dispatcher)->session->account;
    char *country = account->country;
    if (!countryCode)
        *country = 0;
    else
        strncpy(country, countryCode, 4);
    FeslUnknown_00431B50 *countries = static_cast<ConnectionStateMachine *>(dispatcher)->session->countries;
    for (unsigned i = 0; i < countries->GetCount(); ++i)
    {
        FeslUnknown_00431160::Entry *entry = countries->GetAt(i);
        if (strcmp(countryCode, entry->code) == 0)
        {
            account->flag33C = static_cast<char>(entry->unk8C);
            break;
        }
    }
    FeslUnknown_00431D70 record(1, countryCode);
    dispatcher->FUN_0042C430(10, reinterpret_cast<int>(&record));
}

// FUNCTION: 0x004335D0
void ConnectionState18::vf0C()
{
    if (active && static_cast<ConnectionStateMachine *>(dispatcher)->unk124 <= 0)
    {
        DAT_00C1DA20->GetStateListeners()->FUN_00433210(&FeslUnknown_0041CC70::vf18);
        ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
        if (machine->unk74 || machine->unk78)
        {
            DAT_00C1DA20->vf39();
            static_cast<ConnectionStateMachine *>(dispatcher)->hub->FUN_0041E430();
            static_cast<ConnectionStateMachine *>(dispatcher)->unk74 = 0;
            static_cast<ConnectionStateMachine *>(dispatcher)->unk78 = 0;
        }
        if (!static_cast<ConnectionStateMachine *>(dispatcher)->unk1B4)
            DirtySDK::NetConnDisconnect();
        static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->FUN_0041F620();
        if (!activation.unk0C)
        {
            if (!activation.unk04)
                static_cast<ConnectionStateMachine *>(dispatcher)
                    ->GetListeners()
                    ->FUN_00433210(&ConnectionListener::OnConnectionClosed);
            else
                static_cast<ConnectionStateMachine *>(dispatcher)->FUN_00432700(activation.unk04, activation.unk08);
        }
        static_cast<ConnectionStateMachine *>(dispatcher)->unk104[0] = 0;
        static_cast<ConnectionStateMachine *>(dispatcher)->unk128 = false;
        Debug::GetInstance()->vf28();
        active = false;
        if (activation.unk0C == 2)
            dispatcher->FUN_0042C430(2, 0);
        else if (activation.unk0C == 1)
        {
            Reopen reopen;
            reopen.unk04 = activation.unk10;
            reopen.type = 8;
            dispatcher->FUN_0042C430(1, reinterpret_cast<int>(&reopen));
        }
    }
}

// Creates the connection states and registers each with the dispatcher under its key.
// FUNCTION: 0x00432E20
void DefaultConnectionManager::RegisterStates()
{
    StateMachine *machine = dispatcher;
    machine->FUN_0042EFB0(0, new ConnectionState0(machine));
    machine->FUN_0042EFB0(1, new ConnectionState1(machine));
    machine->FUN_0042EFB0(2, new ConnectionState2(machine));
    machine->FUN_0042EFB0(3, new ConnectionState3(machine));
    machine->FUN_0042EFB0(4, new ConnectionState4(machine));
    machine->FUN_0042EFB0(6, new ConnectionState6(machine));
    machine->FUN_0042EFB0(5, new ConnectionState5(machine));
    machine->FUN_0042EFB0(7, new ConnectionState7(machine));
    machine->FUN_0042EFB0(8, new ConnectionState8(machine));
    machine->FUN_0042EFB0(9, new ConnectionState9(machine));
    machine->FUN_0042EFB0(10, new ConnectionState10(machine));
    machine->FUN_0042EFB0(11, new ConnectionState11(machine));
    machine->FUN_0042EFB0(12, new ConnectionState12(machine));
    machine->FUN_0042EFB0(13, new ConnectionState13(machine));
    machine->FUN_0042EFB0(14, new ConnectionState14(machine));
    machine->FUN_0042EFB0(15, new ConnectionState15(machine));
    machine->FUN_0042EFB0(17, new ConnectionState17(machine));
    machine->FUN_0042EFB0(16, new ConnectionState16(machine));
    machine->FUN_0042EFB0(18, new ConnectionState18(machine));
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
