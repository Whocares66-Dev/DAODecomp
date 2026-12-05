// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/CountryRecord.h"
#include "Fesl/CountryTableInterface.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/LoginReply.h"
#include "Fesl/SessionNames.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/TextList.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/NetConn.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/SystemService.h"
#include "Fesl/ConnectionState6.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/ChunkService.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionState1.h"
#include "Fesl/ConnectionState2.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/ConnectionState18.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState15.h"
#include "Fesl/NameActivation.h"
#include "Fesl/AccountInfo.h"
#include <time.h>
#include "Fesl/TxnService.h"
#include "Fesl/Debug.h"

Fesl::ConnectionManagerImpl *DAT_00C1DA20 = 0;
__int64 FUN_00420D40();
using namespace Fesl;

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

extern Fesl::FeslTransactionTransport DAT_00BF1DDC;

Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub); // 0x00428400

Fesl::AriesConnection *FUN_00426D60(int size); // 0x00426D60

__forceinline Fesl::StateHandler::~StateHandler()
{
}

Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub);                 // 0x0042B8B0
Fesl::UserManagerImpl *FUN_00443550(ServiceHubImpl *hub);                // 0x00443550
void FUN_0042EBD0();                                                     // 0x0042EBD0: idles the FESL services
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction); // 0x0042F070: logs a packet

__forceinline Fesl::TxnPacket::TxnPacket()
{
    data = 0;
    length = 0;
    capacity = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    packetMode = 4;
    encrypted = 0;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
}

Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub); // 0x00428400
Fesl::AriesConnection *FUN_00426D60(int size);             // 0x00426D60

// From src/ThirdParty_Fesl/0x00430000_FUN_00430000.cpp
// FUNCTION: 0x00430000
void ServiceHubImpl::InitializeTransport()
{
    if (hostResolver)
        return;
    hostResolver = FUN_00428400(this);
    feslConnection = FUN_00426D60(static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())
                                      ->GetPacketFragmentationSize());
    feslConnection->SetTimeout(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(0x36d0, 0) : malloc(0x36d0);
    TransactorImpl *transactor = mem ? new (mem) TransactorImpl(this) : 0;
    feslTransactor = transactor;
    feslConnection->SetListener(transactor);
    feslTransactor->transport = feslConnection;
    feslTransactor->transactionTransport = &DAT_00BF1DDC;
    AddListener(feslTransactor);
}

// From src/ThirdParty_Fesl/0x004303C0_FUN_004303C0.cpp
// FUNCTION: 0x004303C0
bool TransactorImpl::FUN_004303C0(TxnPacket *packet, int id)
{
    PendingTransaction *transaction;
    if (id)
        transaction = FUN_00425020(id);
    else if (activeTransaction)
        transaction = FUN_00425020(activeTransaction);
    else
    {
        transaction = FUN_0042FC80();
        if (transaction)
            activeTransaction = transaction->id;
    }
    if (transaction)
    {
        if (FUN_00424CE0(packet, transaction))
            FUN_00425060(transaction);
        return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00430430_FUN_00430430.cpp
// Starts a transaction and waits for its completion.
// FUNCTION: 0x00430430
void TransactorImpl::FUN_00430430(TxnPacket *request, TxnPacket *response, unsigned timeout)
{
    response->Clear();
    if (request->GetStatusValue())
    {
        response->SetStatus(-103);
        return;
    }
    int kind = request->GetUnk28();
    if (kind != stateNotifier->GetValue())
    {
        response->SetStatus(-105);
        return;
    }
    if (dispatchDepth)
    {
        response->SetStatus(-109);
        return;
    }
    PendingTransaction *entry = FUN_0042FC80();
    entry->response = response;
    FUN_004209F0(entry, timeout);
    transactionTransport->vf04(request, entry->id);
    request->SetUnk24(entry->id);
    response->SetUnk24(entry->id);
    entry->state = 1;
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    NullLogger *log = FUN_00425C00();
    entry->debugError = log->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!entry->debugError)
    {
        if (FUN_0042FB90(request, "->B"))
        {
            response->SetStatus(-111);
            return;
        }
    }
    else
        ++submittedTransactionCount;
    CriticalSection &clock = DAT_00BF1DD4;
    FUN_0042EBD0();
    clock.Sleep(10);
    while (DAT_00C1DA20->GetConnectionState())
    {
        if (entry->state == 2 || entry->state == 0)
        {
            FUN_00425060(entry);
            return;
        }
        FUN_0042EBD0();
        clock.Sleep(10);
    }
}

// From src/ThirdParty_Fesl/0x00430720_FUN_00430720.cpp
// FUNCTION: 0x00430720
int TransactorImpl::Send(TxnPacket *request)
{
    if (request->GetStatusValue())
        return -103;
    int kind = request->GetUnk28();
    if (kind != stateNotifier->GetValue())
        return -105;
    PendingTransaction *transaction = FUN_0042FC80();
    CriticalSection &clock = DAT_00BF1DD4;
    unsigned timeout = clock.GetTickCount() + 10000;
    transaction->timeout = timeout;
    if (!deadline || timeout < deadline)
        deadline = timeout;
    transaction->state = 1;
    transactionTransport->vf04(request, transaction->id);
    request->SetUnk24(transaction->id);
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    volatile int result = 0;
    NullLogger *log = NullLogger::GetInstance();
    transaction->debugError = log->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!transaction->debugError)
        return FUN_0042FB90(request, "->O");
    ++submittedTransactionCount;
    return result;
}

// From src/ThirdParty_Fesl/0x00430D70_FUN_00430D70.cpp
// Processes an incoming FESL transaction and its payload.
// FUNCTION: 0x00430D70
void TransactorImpl::OnPacket(FeslAriesPacket *packet)
{
    const char *payload = packet->payload;
    TxnPacket data;
    data.Reset();
    data.data = const_cast<char *>(payload);
    data.chunkCount = 1;
    data.capacity = packet->size;
    data.flags = packet->subtype;
    data.messageType = packet->type;
    data.value.address = packet->fields.address;
    data.value.port = packet->fields.port;
    data.status = transactionTransport->vf0C(&data);
    int key = transactionTransport->vf08(&data);
    data.transactionId = key;
    if (transactionTransport->vf20(&data))
    {
        if (!FUN_004303C0(&data, key))
            FUN_0042F070(packet, "<-[bad]");
    }
    else if (key && !transactionTransport->vf1C(&data))
    {
        PendingTransaction *entry = FUN_00425020(key);
        if (!entry)
        {
            FUN_0042F070(packet, "<-U");
            if (!FUN_00424B90(&data))
                DAT_00C1D9E8->Printf(0, "Error: Unknown inbound txn (tid %d not found).  Dropping txn...\n", key);
        }
        else if (entry->response)
        {
            FUN_0042F070(packet, "<-B");
            entry->response->flags = data.flags;
            entry->response->messageType = data.messageType;
            entry->response->status = data.status;
            TxnPacket *block = entry->response;
            if (!block->chunkCount)
                block->AppendData(packet->payload, packet->size);
            else if (block->capacity < (unsigned)packet->size)
            {
                if (block->first)
                    block->AppendData(packet->payload, packet->size);
                else
                    block->status = -100;
            }
            else
            {
                block->length = packet->size;
                memcpy(entry->response->data, packet->payload, packet->size);
            }
            entry->state = 2;
        }
        else
        {
            FUN_0042F070(packet, entry->HasCallback() ? "<-N" : "<-O");
            if (entry->HasCallback())
            {
                ++dispatchDepth;
                entry->Invoke(&data);
                --dispatchDepth;
            }
            else if (entry->HasStatusCallback())
            {
                ++dispatchDepth;
                entry->InvokeStatusCallback(&data);
                --dispatchDepth;
            }
            FUN_00425060(entry);
        }
    }
    else
    {
        FUN_0042F070(packet, "<-A");
        FUN_00424B90(&data);
    }
}

// From src/ThirdParty_Fesl/0x00431160_FUN_00431160.cpp
// FUNCTION: 0x00431160 Fesl::CountryTableInterface::`scalar deleting destructor'
void EmitCountryListInterfaceDestructor(CountryTableInterface *list)
{
    list->CountryTableInterface::~CountryTableInterface();
}

// Emit the deleting destructor for the account-service interface vftable.
// FUNCTION: 0x00431180 Fesl::TxnService::`scalar deleting destructor'
void EmitAccountServiceDestructor(Fesl::TxnService *service)
{
    service->TxnService::~TxnService();
}

// From src/ThirdParty_Fesl/0x004311A0_FUN_004311A0.cpp
// FUNCTION: 0x004311A0 Fesl::ConnectionManager::`scalar deleting destructor'
void EmitConnectionInterfaceDestructor(ConnectionManager *connection)
{
    connection->ConnectionManager::~ConnectionManager();
}

__forceinline ConnectionState13::~ConnectionState13()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// From src/ThirdParty_Fesl/0x004311F0_FUN_004311F0.cpp
// FUNCTION: 0x004311F0
LoginCredentials &LoginCredentials::operator=(const LoginCredentials &other)
{
    const char *src = other.text04;
    char *dst = text04;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x80);
    src = other.text84;
    dst = text84;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x20);
    src = other.textA4;
    dst = textA4;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    encrypted = other.encrypted;
    return *this;
}

// From src/ThirdParty_Fesl/0x00431280_FUN_00431280.cpp
// FUNCTION: 0x00431280
LoginReply::LoginReply(TxnPacket *packet)
{
    reply = packet;
    reply->GetString("lkey", lkey, 128);
    userId = reply->GetNumber64("userId", 0);
    if (!reply->GetString("encryptedLoginInfo", encryptedLoginInfo, 1024))
        encryptedLoginInfo[0] = 0;
    reply->GetString("nuid", nuid, 128);
}

// From src/ThirdParty_Fesl/0x00431300_FUN_00431300.cpp
// Copies the first 0x400 bytes and then the trailing 0x40-byte region.
// FUNCTION: 0x00431300
SessionNames &SessionNames::operator=(const SessionNames &other)
{
    if (other.text == 0)
    {
        text[0] = 0;
    }
    else
    {
        strncpy(text, other.text, 0x400);
    }

    const char *tail = other.shortText;
    char *destination = shortText;
    if (tail == 0)
    {
        *destination = 0;
        return *this;
    }

    strncpy(destination, tail, 0x40);
    return *this;
}

// From src/ThirdParty_Fesl/0x00431710_FUN_00431710.cpp
// Frees existing strings and copies up to four input strings.
// FUNCTION: 0x00431710
void NameRequest::SetStrings(const char **source, int count)
{
    NameRequest *self = this;
    int i = 0;
    int zero = i;
    if (self->stringCount > i)
    {
        for (int j = i; j < self->stringCount; ++j)
            Allocator::GetInstance()->vf08_Free(self->strings[j], zero);
        Allocator::GetInstance()->vf08_Free(self->strings, 2);
        self->strings = (char **)zero;
        self->stringCount = zero;
    }
    if (count > i)
    {
        if (count > 4)
            count = 4;
        self->strings = (char **)Allocator::GetInstance()->vf07_Allocate(count * 4, zero);
        for (; i < count; ++i)
        {
            const char *s = source[i];
            char *p;
            if (!s)
                p = 0;
            else
            {
                unsigned len = (unsigned)strlen(s);
                p = (char *)Allocator::GetInstance()->vf07_Allocate(len + 1, 0);
                strcpy(p, s);
            }
            self->strings[i] = p;
        }
        self->stringCount = count;
    }
}

// From src/ThirdParty_Fesl/0x00431810_FUN_00431810.cpp
// FUNCTION: 0x00431810
unsigned ConnectionManagerImpl::vf05()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner == 0)
        return 0;
    return owner->connectionMode;
}

// From src/ThirdParty_Fesl/0x00431820_FUN_00431820.cpp
// FUNCTION: 0x00431820
int ConnectionManagerImpl::GetConnectionState() const
{
    if (dispatcher != 0)
    {
        return dispatcher->connectionState;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431830_FUN_00431830.cpp
// FUNCTION: 0x00431830
int ConnectionManagerImpl::vf03()
{
    if (dispatcher != 0)
    {
        return dispatcher->networkState;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431840_FUN_00431840.cpp
// FUNCTION: 0x00431840
char *ConnectionManagerImpl::vf26()
{
    if (dispatcher != 0)
    {
        return dispatcher->text84;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431850_FUN_00431850.cpp
// FUNCTION: 0x00431850
SessionSettings *ConnectionManagerImpl::GetSessionSettings()
{
    if (dispatcher != 0)
    {
        return &dispatcher->session->settings;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431870_FUN_00431870.cpp
// FUNCTION: 0x00431870
char *ConnectionManagerImpl::vf27()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
    {
        return owner->sessionText;
    }
    return 0;
}

// FUNCTION: 0x00431880
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetServerTime()
{
    __int64 now = FUN_00420D40();
    serverTime.SetFromTime64(serverTimeOffset + now);
    return &serverTime;
}

// FUNCTION: 0x004318B0
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetLocalServerTime()
{
    __time64_t now = _time64(0);
    tm utc = *_gmtime64(&now);
    __time64_t local = _mktime64(&utc);
    int offset = (int)_difftime64(local, now);
    __int64 result = serverTimeOffset - offset + now;
    if (utc.tm_isdst)
        result += 3600;
    localServerTime.SetFromTime64(result);
    return &localServerTime;
}

// FUNCTION: 0x00431950
void Fesl::ConnectionManagerImpl::SetServerTime(FeslDateTime *time)
{
    FeslDateTime now;
    now.SetFromTime64(FUN_00420D40());
    serverTimeOffset = time->ToTime64() - now.ToTime64();
}

// FUNCTION: 0x004319A0
void Fesl::ConnectionManagerImpl::SetServerTimeFields(int month, int day, int year, int hour, int minute, int second)
{
    FeslDateTime date;
    date.SetDateTime(month, (signed char)day, (short)year, (unsigned char)hour, (unsigned char)minute,
                     (unsigned char)second);
    serverTimeOffset = date.ToTime64() - FUN_00420D40();
}

// From src/ThirdParty_Fesl/0x00431A10_FUN_00431A10.cpp
// FUNCTION: 0x00431A10
char *ConnectionManagerImpl::vf31()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
    {
        SessionSettings *settings = &owner->session->settings;
        if (settings != 0)
            return settings->locale;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431BC0_FUN_00431BC0.cpp
// Whether someone born on the given date is old enough for the country's
// first age limit, by the server's local date.
// FUNCTION: 0x00431BC0
bool CountryTable::vf08(const char *code, int day, int month, int year)
{
    Entry *item = FindByCode(code);
    if (!item)
        return false;
    int threshold = item->minimumAge;
    FeslDateTime *date = FUN_0041E260()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

// From src/ThirdParty_Fesl/0x00431F40_FUN_00431F40.cpp
// Shuts the network down unless the dispatcher was told to keep it.
// FUNCTION: 0x00431F40
void DefaultConnectionManager::vf37()
{
    if ((dispatcher->flags12C & 1) == 0)
    {
        int status = DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0);
        if (status != 0)
        {
            DirtySDK::NetConnShutdown(0);
        }
    }
}

// From src/ThirdParty_Fesl/0x004323C0_FUN_004323C0.cpp
// FUNCTION: 0x004323C0
void Fesl::ConnectionManagerImpl::Tick()
{
    if (dispatcher)
    {
        if (!(dispatcher->flags12C & 2))
            DirtySDK::NetConnIdle();
        ConnectionStateHandler *handler = dispatcher->activeHandler;
        if (handler)
            handler->vf0C();
    }
    vf40();
}

// FUNCTION: 0x00432400
void ConnectionManagerImpl::vf04(int value)
{
    if (GetConnectionState() != 5 && dispatcher && value != dispatcher->connectionMode)
    {
        dispatcher->connectionMode = value;
        stateListeners.Notify1(&ConnectionLifecycleListener::vf08, value);
    }
}

// From src/ThirdParty_Fesl/0x00432440_FUN_00432440.cpp
// FUNCTION: 0x00432440
void Fesl::ConnectionManagerImpl::vf07(const char *text)
{
    if (dispatcher)
    {
        char *dst = dispatcher->session->customText;
        if (!text)
        {
            *dst = 0;
        }
        else
        {
            strncpy(dst, text, 0x80);
        }
        dispatcher->activeHandler->vf18();
    }
}

// From src/ThirdParty_Fesl/0x00432490_FUN_00432490.cpp
// Forwards to slot 7 of the dispatcher's active handler.
// FUNCTION: 0x00432490
void ConnectionManagerImpl::vf08()
{
    ConnectionStateMachine *p = dispatcher;
    if (p != 0)
        p->activeHandler->vf1C();
}

// From src/ThirdParty_Fesl/0x004324B0_FUN_004324B0.cpp
// FUNCTION: 0x004324B0
void Fesl::ConnectionManagerImpl::vf12()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf24();
}

// FUNCTION: 0x004324D0
void ConnectionManagerImpl::vf13(int a, int b)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf34(a, b);
}

// FUNCTION: 0x004324F0
void ConnectionManagerImpl::vf14()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf10();
}

// FUNCTION: 0x00432510
void ConnectionManagerImpl::vf15(const char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf3C(value);
}

// FUNCTION: 0x00432530
void ConnectionManagerImpl::vf16(const char *countryCode)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf28(countryCode);
}

// From src/ThirdParty_Fesl/0x00432550_FUN_00432550.cpp
// FUNCTION: 0x00432550
void Fesl::ConnectionManagerImpl::vf17(bool value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf2C(value);
}

// From src/ThirdParty_Fesl/0x00432570_FUN_00432570.cpp
// FUNCTION: 0x00432570
void Fesl::ConnectionManagerImpl::vf18()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf30();
}

// From src/ThirdParty_Fesl/0x00432590_FUN_00432590.cpp
// FUNCTION: 0x00432590
void ConnectionManagerImpl::vf20(const char *nuid, const char *password, char encrypted)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(nuid, password, 0, encrypted);
}

// From src/ThirdParty_Fesl/0x004325C0_FUN_004325C0.cpp
// FUNCTION: 0x004325C0
void Fesl::ConnectionManagerImpl::vf19(const char *info)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(0, 0, info, 0);
}

// From src/ThirdParty_Fesl/0x004325E0_FUN_004325E0.cpp
// Forwards the argument to virtual slot 16 of the inner object's target, if
// present.
// FUNCTION: 0x004325E0
void Fesl::ConnectionManagerImpl::vf22(const char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf40(value);
}

// FUNCTION: 0x00432600
void ConnectionManagerImpl::vf21(const NameRequest *request)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf44(request);
}

// FUNCTION: 0x00432620
void ConnectionManagerImpl::vf23(char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf48(value);
}

// FUNCTION: 0x00432640
void ConnectionManagerImpl::vf09()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf4C();
}

// FUNCTION: 0x00432660
void ConnectionManagerImpl::vf10()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf50();
}

// FUNCTION: 0x00432680
void ConnectionManagerImpl::vf11()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf54();
}

// Searches the listener list and clears the matching entry.
// From src/ThirdParty_Fesl/0x004332E0_FUN_004332E0.cpp
// FUNCTION: 0x004332E0
void ConnectionManagerImpl::RemoveConnectionListener(ConnectionListener *listener)
{
    if (listener)
    {
        void **p = listeners.entries.first;
        if (p != listeners.entries.last)
        {
            do
            {
                if (*p == listener)
                {
                    *p = 0;
                    return;
                }
                ++p;
            } while (p != listeners.entries.last);
        }
    }
}

// From src/ThirdParty_Fesl/0x00433310_FUN_00433310.cpp
// Clears a matching listener from the state listeners.
// FUNCTION: 0x00433310
void ConnectionManagerImpl::RemoveStateListener(ConnectionLifecycleListener *listener)
{
    void *value = listener;
    if (value != 0)
    {
        void **p = stateListeners.entries.first;
        if (p != stateListeners.entries.last)
        {
            for (;;)
            {
                if (*p == value)
                    break;
                ++p;
                if (p != stateListeners.entries.last)
                    continue;
                else
                    return;
            }
            *p = 0;
        }
    }
}

// FUNCTION: 0x00433340
void ConnectionManagerImpl::vf06(const SessionSettings *settings)
{
    if (dispatcher)
    {
        dispatcher->session->settings = *settings;
        dispatcher->activeHandler->vf14();
    }
}

// From src/ThirdParty_Fesl/0x00433700_FUN_00433700.cpp
// Wraps the receiver and member callback and forwards the request to virtual
// slot 2.
// FUNCTION: 0x00433700
void TransactorImpl::SendRequest(TxnPacket *request, AchievementManagerImpl *receiver, DefinitionCallback method,
                                 int flags, int timeout)
{
    MemberCallback callback;
    callback.receiver = receiver;
    memset(callback.storage.words, 0, sizeof(callback.storage.words));
    unsigned words[4];
    memcpy(words, &method, sizeof(method));
    words[2] = callback.storage.words[2];
    words[3] = callback.storage.words[3];
    callback.dispatch = FUN_00431FA0;
    memcpy(callback.storage.words, words, sizeof(words));
    SendWithCallback(request, callback, (void *)flags, timeout);
}

// From src/ThirdParty_Fesl/0x00433970_FUN_00433970.cpp
// FUNCTION: 0x00433970
ConnectionManagerImpl::ConnectionManagerImpl(ConnectionStateMachine *owner) : dispatcher(owner)
{
    if (dispatcher != 0)
    {
        dispatcher->overrideListeners = &listeners;
    }
}

// From src/ThirdParty_Fesl/0x004339E0_FUN_004339E0.cpp
// FUNCTION: 0x004339E0
__int64 ConnectionManagerImpl::vf30()
{
    return serverTimeOffset;
}

// Clears the dispatcher's listener override, then destroys the two listener lists and the two date-times.
// From src/ThirdParty_Fesl/0x004339F0_FUN_004339F0.cpp
// FUNCTION: 0x004339F0
Fesl::ConnectionManagerImpl::~ConnectionManagerImpl()
{
    if (dispatcher)
        dispatcher->overrideListeners = 0;
}

// From src/ThirdParty_Fesl/0x00433A80_FUN_00433A80.cpp
// FUNCTION: 0x00433A80
CountryTableInterface::Entry *CountryTable::GetAt(unsigned index)
{
    return (*entries)[index];
}

// FUNCTION: 0x00433DE0 Fesl::ConnectionManagerImpl::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00433E10_FUN_00433E10.cpp
// Reports a category and message through the dispatcher with no error code.
// FUNCTION: 0x00433E10
void ConnectionManagerImpl::vf24(int category, const char *message)
{
    if (dispatcher)
        dispatcher->ReportError(0, 0, category, message);
}

// From src/ThirdParty_Fesl/0x00433E30_FUN_00433E30.cpp
// FUNCTION: 0x00433E30
void ConnectionManagerImpl::ReportError(int error, int severity, int category, const char *message)
{
    if (dispatcher)
        dispatcher->ReportError(error, severity, category, message);
}

// From src/ThirdParty_Fesl/0x00433E40_FUN_00433E40.cpp
// Returns the entry count, or 0 without a vector.
// FUNCTION: 0x00433E40
unsigned CountryTable::GetCount()
{
    Entries *a = entries;
    if (a != 0)
    {
        return a->size();
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00433E60_FUN_00433E60.cpp
// FUNCTION: 0x00433E60
const char *TextList::GetAt(unsigned index)
{
    return (*strings)[index]->c_str();
}

// The same body as CountryTable::GetCount, folded with it at 0x00433E40.
unsigned TextList::GetCount()
{
    Strings *a = strings;
    if (a != 0)
    {
        return a->size();
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00433E80_FUN_00433E80.cpp
// Frees the entries (0x00433800), restores the interface table 0x00AE4B64 and
// frees the list with FESL::Free.
// FUNCTION: 0x00433E80 Fesl::CountryTable::`scalar deleting destructor'
CountryTable *Emit_00433E80()
{
    return new CountryTable;
}

// From src/ThirdParty_Fesl/0x00436290_FUN_00436290.cpp
// FUNCTION: 0x00436290
void Fesl::ConnectionManagerImpl::AddConnectionListener(ConnectionListener *listener)
{
    if (listener != 0)
        listeners.Add(listener);
}

// From src/ThirdParty_Fesl/0x004362B0_FUN_004362B0.cpp
// FUNCTION: 0x004362B0
void Fesl::ConnectionManagerImpl::AddStateListener(ConnectionLifecycleListener *listener)
{
    if (listener != 0)
        stateListeners.Add(listener);
}

struct FeslObject;
struct FeslResult;
struct FeslResultVtable
{
    void *pad;
    int(__thiscall *get)(FeslResult *);
};
struct FeslResult
{
    FeslResultVtable *vtable;
};
struct FeslObjectVtable
{
    void *pad[4];
    FeslResult *(__thiscall *get)(FeslObject *);
};
struct FeslObject
{
    FeslObjectVtable *vtable;
};
extern bool DAT_00C1D9FC, DAT_00C1D9FD;
void *__cdecl FUN_0041CDD0(unsigned, const char *, int);
void __cdecl FUN_0041CDE0(void *, int);
void FUN_00427E20();
ServiceHubImpl *FUN_00430B10();

// Initializes Fesl services and checks the supplied object's configuration.
// FUNCTION: 0x004310B0
int FUN_004310B0(FeslObject *p)
{
    int status;
    if (!p || p != reinterpret_cast<FeslObject *>(DAT_00C1DA08))
        status = -114;
    else
    {
        if (!DAT_00C1D9E0)
        {
            void *mem = malloc(sizeof(Fesl::AllocatorImpl));
            DAT_00C1D9E0 = mem ? ::new (mem) Fesl::AllocatorImpl(FUN_0041CDD0, FUN_0041CDE0) : 0;
            DAT_00C1D9FC = 1;
        }
        if (!DAT_00C1D9E8)
        {
            Fesl::Debug::Init();
            DAT_00C1D9FD = 1;
        }
        FUN_00430B10();
        FeslResult *result = p->vtable->get(p);
        ServiceHubImpl *x = DAT_00C1D9E4;
        status = Fesl::DefaultConnectionManager::FUN_00435AA0(x, result->vtable->get(result));
        if (status)
        {
            FUN_00427E20();
            status = -115;
        }
    }
    return status;
}

static __forceinline void CopyText(char *destination, const char *source, size_t size)
{
    if (!source)
        *destination = 0;
    else
        strncpy(destination, source, size);
}

// FUNCTION: 0x00431350
Fesl::AccountInfo::AccountInfo()
{
    flag33C = 0;
    flag33D = 0;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    accountVersion = 1;
}

// FUNCTION: 0x004313C0
Fesl::AccountInfo::AccountInfo(const char *newName, const char *newPassword, const FeslDate *newBirthDate,
                               const char *newText128, const char *newCountry, const char *newTextA0, char newFlag33C,
                               char newFlag33D)
{
    flag33C = newFlag33C;
    flag33D = newFlag33D;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    if (newName)
        strncpy(name, newName, sizeof(name));
    if (newPassword)
        strncpy(password, newPassword, sizeof(password));
    if (newTextA0)
        strncpy(textA0, newTextA0, sizeof(textA0));
    if (newCountry)
        strncpy(country, newCountry, sizeof(country));
    if (newBirthDate)
        birthDate = *newBirthDate;
    if (newText128)
        strncpy(text128, newText128, sizeof(text128));
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    accountVersion = 1;
}

// FUNCTION: 0x004314E0
inline __declspec(noinline) Fesl::AccountInfo::~AccountInfo()
{
}

void EmitAccountInfoDtor(Fesl::AccountInfo *p)
{
    p->~AccountInfo();
}

// FUNCTION: 0x004314F0
Fesl::AccountInfo &Fesl::AccountInfo::operator=(const AccountInfo &other)
{
    CopyText(name, other.name, sizeof(name));
    CopyText(password, other.password, sizeof(password));
    CopyText(textA0, other.textA0, sizeof(textA0));
    CopyText(country, other.country, sizeof(country));
    CopyText(language, other.language, sizeof(language));
    birthDate.SetDate(other.birthDate.month, other.birthDate.day, other.birthDate.year);
    CopyText(text128, other.text128, sizeof(text128));
    flag33C = other.flag33C;
    flag33D = other.flag33D;
    CopyText(text150, other.text150, sizeof(text150));
    CopyText(text183, other.text183, sizeof(text183));
    CopyText(text1B6, other.text1B6, sizeof(text1B6));
    CopyText(text236, other.text236, sizeof(text236));
    CopyText(text2B6, other.text2B6, sizeof(text2B6));
    CopyText(text2F6, other.text2F6, sizeof(text2F6));
    accountVersion = other.accountVersion;
    return *this;
}

// FUNCTION: 0x004316E0
void Fesl::AccountInfo::SetLanguage(const char *text)
{
    CopyText(language, text, sizeof(language));
}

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

// FUNCTION: 0x00432220
Fesl::SessionSettings &Fesl::SessionSettings::operator=(const SessionSettings &other)
{
    mode = other.mode;
    flags = other.flags;
    const char *src = other.names.text;
    char *dst = names.text;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    src += 0x400;
    dst += 0x400;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x40);
    enabled = other.enabled;
    flag449 = other.flag449;
    for (int i = 0; i < 16; ++i)
        locale[i] = other.locale[i];
    return *this;
}

// FUNCTION: 0x004322F0
Fesl::SessionSettings::SessionSettings(const char *locale, int mode, int flags, const SessionNames *names)
{
    this->mode = mode;
    this->flags = flags;
    char *p = this->names.text;
    p[0] = 0;
    p[0x400] = 0;
    enabled = 0;
    flag449 = 0;
    if (names)
        this->names = *names;
    char *dst = this->locale;
    *dst = 0;
    if (!locale)
    {
        *dst = (char)(int)locale;
        return;
    }
    strncpy(dst, locale, 0x10);
}

// FUNCTION: 0x00432360
Fesl::NameRequest::NameRequest(const char *name, bool flag, const char **strings, int count)
{
    this->flag = flag;
    this->strings = 0;
    stringCount = 0;
    if (name != 0)
    {
        strncpy(this->name, name, 0x3f);
        this->name[0x3f] = 0;
    }
    SetStrings(strings, count);
}

// FUNCTION: 0x004323B0
inline __declspec(noinline) Fesl::NameRequest::~NameRequest()
{
    SetStrings(0, 0);
}

void EmitNameRequestDtor(Fesl::NameRequest *p)
{
    p->~NameRequest();
}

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

// Frees each entry, the vector's storage and the vector.
// FUNCTION: 0x00433800
void Fesl::CountryStore::Clear()
{
    if (entries)
    {
        for (Entries::iterator it = entries->begin(), end = entries->end(); it != end; ++it)
            Allocator::GetInstance()->vf08_Free(*it, 0);
        entries->~Entries();
        Allocator::GetInstance()->vf08_Free(entries, 0);
        entries = 0;
    }
}

// Releases each entry, its backing storage, and the containing list.
// FUNCTION: 0x00433890
void Fesl::TextStore::Clear()
{
    if (strings)
    {
        Strings::iterator end = strings->end();
        for (Strings::iterator p = strings->begin(); p != end; ++p)
        {
            (*p)->~basic_string();
            Fesl::Allocator::GetInstance()->vf08_Free(*p, 0);
        }
        strings->~Strings();
        Fesl::Allocator::GetInstance()->vf08_Free(strings, 0);
        strings = 0;
    }
}

template <> void CountryStore::Entries::reserve(CountryStore::Entries::size_type);
template <> void TextStore::Strings::reserve(TextStore::Strings::size_type);
template <> eastl::string &eastl::string::assign(const char *, const char *);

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

// FUNCTION: 0x004359F0
void __fastcall FUN_004359F0(Fesl::CountryStore *self, const Fesl::CountryRecord *, const Fesl::CountryRecord *source)
{
    if (!self->entries)
    {
        self->Clear();
        if (!self->entries)
        {
            Fesl::CountryStore::Entries *p =
                static_cast<Fesl::CountryStore::Entries *>(Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0));
            self->entries = p;
            if (p)
            {
                p->mpBegin = 0;
                p->mpEnd = 0;
                p->mpCapacity = 0;
                p->mAllocator.eastl::allocator::allocator("EASTL vector");
            }
        }
    }
    Fesl::CountryTableInterface::Entry *p =
        static_cast<Fesl::CountryTableInterface::Entry *>(Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0));
    if (p)
        memset(p, 0, 0x90);
    memcpy(p, source, sizeof(*p));
    self->entries->push_back(p);
}

// FUNCTION: 0x00435C60
void Fesl::CountryTable::vf10(const char *code, int destination)
{
    Entry record;
    unsigned index = 0;
    for (unsigned i = 0; i < GetCount(); ++index, ++i)
    {
        Entry *p = GetAt(i);
        if (strcmp(p->code, code) == 0)
        {
            record = *p;
            break;
        }
    }
    if (index < GetCount())
    {
        if (entries && (int)index < (int)entries->size() && (int)index >= 0)
        {
            Entries &v = *entries;
            Entries::iterator it = v.begin() + index;
            Entry *value = *it;
            v.erase(it);
            Fesl::Allocator::GetInstance()->vf08_Free(value, 0);
        }
        if (entries)
        {
            Entry *p = static_cast<Entry *>(Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0));
            if (p)
                memset(p, 0, 0x90);
            *p = record;
            entries->insert(entries->mpBegin + destination, p);
        }
    }
}

// FUNCTION: 0x00436160
void Fesl::TextStore::Reserve(int count)
{
    Clear();
    if (!strings)
    {
        strings = (Strings *)Fesl::Allocator::GetInstance()->vf07_Allocate(sizeof(Strings), 0);
        Strings *p = strings;
        if (p)
            new (p) Strings;
    }
    if (count > 0)
        strings->reserve(count);
}

// FUNCTION: 0x004361C0
void Fesl::TextStore::Append(const eastl::string *source)
{
    if (!strings)
    {
        Clear();
        if (!strings)
        {
            TextStore::Strings *newList =
                static_cast<TextStore::Strings *>(Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0));
            strings = newList;
            if (newList)
            {
                newList->mpBegin = 0;
                newList->mpEnd = 0;
                newList->mpCapacity = 0;
                newList->mAllocator.eastl::allocator::allocator("EASTL vector");
            }
        }
    }
    eastl::string *entry = static_cast<eastl::string *>(Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0));
    if (entry)
        entry = new (entry) eastl::string();
    if (source != entry)
        entry->assign(source->begin(), source->end());
    strings->push_back(entry);
}
