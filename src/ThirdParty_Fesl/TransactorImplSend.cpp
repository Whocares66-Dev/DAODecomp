// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/Debug.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;
extern Fesl::FeslTransactionTransport DAT_00BF1DDC;

Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub);
Fesl::AriesConnection *FUN_00426D60(int size);
void FUN_0042EBD0();
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction);

typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, void *context);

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
