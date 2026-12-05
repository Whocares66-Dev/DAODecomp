// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "TransactorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/FrameworkParameters.h"
#include "DirtySDK/Util.h"
#include <string.h>
#include <stdio.h>
#include "ServiceHubImpl.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/GameRecord.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "DirtySDK/TagField.h"
#include "Fesl/FeslUnknown_00420960.h"
#include <intrin.h>
#include "Fesl/TxnService.h"
#include <stdlib.h>
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "DirtySDK/NetConn.h"
#include "ErrorQueue.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/ConnectionState17.h"
#include "Fesl/ConnectionState0.h"
#include "Fesl/ConnectionState4.h"
#include "Fesl/LoginActivation.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/MemberCallback.h"
namespace Fesl
{
extern HandlerKey g_chunkCmdGetNextChunk;
}
extern Fesl::GlobalCriticalSection DAT_00BF1DD4;
Fesl::HandlerKey DAT_00BF17C8 = {"", 0, 0};
Fesl::HandlerKey DAT_00BF172C = {"", 0, 0};
Fesl::HandlerKey DAT_00BF1738 = {"", 0, 0};
Fesl::HandlerKey DAT_00BF1744 = {"", 0, 0};

using Fesl::TxnPacket;
typedef TransactorImpl::Transactions::base_type TransactionVector;
template <> void TransactionVector::reserve(size_type n);
template <> void TransactionVector::push_back();
template <> void TransactionVector::DoDestroyValues(value_type *first, value_type *last);

__forceinline Fesl::IntrusiveList::IntrusiveList() : count(0), head(0), tail(0)
{
}

__forceinline Fesl::ContainerAllocator::ContainerAllocator(const ContainerAllocator &other)
{
}

static __forceinline void ClearPendingTransaction(Fesl::PendingTransaction *p)
{
    p->state = 0;
    p->id = 0;
    p->response = 0;
    p->context = 0;
    p->timeout = 0;
    p->block = 0;
    p->payloadSize = 0;
    p->callback.Clear();
    p->statusCallback.Clear();
    p->debugError = 0;
}
int FUN_0042F420(TxnPacket *packet, const char *direction, Fesl::AriesConnection *transport);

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

__forceinline bool Fesl::TxnPacket::HasChunks() const
{
    return first != 0 && first != last;
}

__forceinline void *Fesl::IntrusiveList::Append(unsigned bytes)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    Node *node = static_cast<Node *>(DAT_00C1D9E0->vf07_Allocate(bytes + sizeof(Node), 0));
    node->next = 0;
    if (!tail)
        head = node;
    else
        tail->next = node;
    ++count;
    tail = node;
    return node + 1;
}

// From src/ThirdParty_Fesl/0x00420820_FUN_00420820.cpp
// FUNCTION: 0x00420820
void TransactorImpl::OnConnected()
{
    DAT_00C1D9E8->Write("conn made\n");
    stateNotifier->NotifyStateChange(3, 0);
}

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void TransactorImpl::OnClosed()
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    logger->Write("conn broken\n");
    stateNotifier->NotifyStateChange(0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// Logs a connection error and forwards it to the connection state listeners.
// FUNCTION: 0x00420880
void TransactorImpl::OnError(int error)
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    int local = error;
    logger->Printf(0, "conn err %d\n", error);
    stateNotifier->NotifyStateChange(0, &local);
}

// FUNCTION: 0x00420960
TransactorImpl::Slot *TransactorImpl::FUN_00420960()
{
    for (int i = 0; i < 0x20; ++i)
    {
        if (!slots[i].used)
        {
            slots[i].used = true;
            if (i + 1 > slotCount)
                slotCount = i + 1;
            return &slots[i];
        }
    }
    return 0;
}

// FUNCTION: 0x004209A0
TransactorImpl::Slot *TransactorImpl::FUN_004209A0(Fesl::HandlerKey *value)
{
    int i = 0;
    if (value)
    {
        int limit = slotCount;
        Slot *record = slots;
        for (;;)
        {
            _ReadWriteBarrier();
            if (!value || i >= limit)
                break;
            if (record->used && value->Matches(record->key))
                return record;
            ++i;
            ++record;
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x004209F0_FUN_004209F0.cpp
// Sets the transaction's deadline and keeps the earliest one.
// FUNCTION: 0x004209F0
void TransactorImpl::FUN_004209F0(Fesl::PendingTransaction *transaction, unsigned delay)
{
    Fesl::CriticalSection &clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    transaction->timeout = now + delay;
    if (!deadline || transaction->timeout < deadline)
        deadline = transaction->timeout;
}

// FUNCTION: 0x00424A80
TransactorImpl::Slot *TransactorImpl::FUN_00424A80(const char *name)
{
    if (!strcmp(name, DAT_00BF17C8.qualifier))
        return FUN_004209A0(&DAT_00BF17C8);
    if (!strcmp(name, DAT_00BF172C.qualifier))
        return FUN_004209A0(&DAT_00BF172C);
    if (!strcmp(name, DAT_00BF1738.qualifier))
        return FUN_004209A0(&DAT_00BF1738);
    if (!strcmp(name, DAT_00BF1744.qualifier))
        return FUN_004209A0(&DAT_00BF1744);
    return 0;
}

// Dispatches a transaction to its registered handler.
// FUNCTION: 0x00424B90
bool TransactorImpl::FUN_00424B90(Fesl::TxnPacket *fields)
{
    Fesl::TxnService *service = transactionTransport->vf14(owner, fields);
    if (!service)
    {
        char txn[32] = {0};
        const char *field = fields->Find("TXN");
        if (field)
            DirtySDK::TagFieldGetString(field, txn, 32, "");
        else
            txn[0] = 0;
        DAT_00C1D9E8->Printf(0, "Received serviceless TXN: %s\n", txn);
        return false;
    }
    Fesl::HandlerKey *command = reinterpret_cast<Fesl::HandlerKey *>(service->vf04(fields));
    if (command)
    {
        Slot *slot;
        if (command->Matches(Fesl::g_chunkCmdGetNextChunk))
        {
            char chunkTxn[32] = {0};
            fields->GetString("chunkTxn", chunkTxn, 32);
            slot = FUN_00424A80(chunkTxn);
        }
        else
            slot = FUN_004209A0(command);
        if (slot)
        {
            ++dispatchDepth;
            slot->callback.Invoke(fields, slot->context);
            --dispatchDepth;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00424EC0
void TransactorImpl::SendRaw(Fesl::TxnPacket *request, void(__cdecl *callback)(void *, FeslHandler *), void *context,
                             unsigned timeout)
{
    Fesl::MemberCallback cb(callback);
    SendWithCallback(request, cb, context, timeout);
}

// Registers a plain callback for a legacy command through virtual slot 6.
// FUNCTION: 0x00424F80
void TransactorImpl::RegisterCommandHandler(const Fesl::LegacyCommand *command, void(__cdecl *callback)(void *, void *),
                                            void *context)
{
    Fesl::MemberCallback descriptor(callback);
    RegisterHandler(reinterpret_cast<Fesl::HandlerKey *>(const_cast<Fesl::LegacyCommand *>(command)),
                    descriptor.rawWords, reinterpret_cast<int>(context));
}

// FUNCTION: 0x00424FC0
void TransactorImpl::RegisterHandler(Fesl::HandlerKey *key, const int *data, int value)
{
    Slot *slot = FUN_004209A0(key);
    if (!slot)
        slot = FUN_00420960();
    slot->key = *key;
    memcpy(&slot->callback, data, sizeof(slot->callback));
    slot->context = value;
}

// Returns the pending transaction with the given id, or null.
// FUNCTION: 0x00425020
Fesl::PendingTransaction *TransactorImpl::FUN_00425020(int id)
{
    unsigned count = transactions.size();
    unsigned i = 0;
    if (count != 0)
    {
        Fesl::PendingTransaction *p = transactions.begin();
        do
        {
            if (p->id == id)
                return p;
            ++i;
            ++p;
        } while (i < count);
    }
    return 0;
}

// Clears a transaction record and releases its block.
// FUNCTION: 0x00425060
void TransactorImpl::FUN_00425060(Fesl::PendingTransaction *transaction)
{
    if (transaction->id == activeTransaction)
        activeTransaction = 0;
    transaction->Reset();
}

// Processes debug error overrides for pending transactions.
// FUNCTION: 0x004250D0
void TransactorImpl::FUN_004250D0()
{
    unsigned n = transactions.size();
    for (unsigned i = 0; i < n; ++i)
    {
        if (submittedTransactionCount <= 0)
            break;
        Fesl::PendingTransaction *p = &transactions[i];
        if (p->state && p->debugError && p->debugError != -102)
        {
            --submittedTransactionCount;
            if (p->response)
            {
                DAT_00C1D9E8->Printf(0, "TID %i --- returning debug error override, err=%i\n", p->id, p->debugError);
                p->response->SetStatus(p->debugError);
                p->state = 2;
                return;
            }
            if (p->callback.dispatch ? 1 : (int)p->callback.storage.words[0])
            {
                char buffer[256];
                Fesl::TxnPacket fields(buffer, 256);
                DAT_00C1D9E8->Printf(0, "TID %i --- returning debug error override, err=%i\n", p->id, p->debugError);
                transactionTransport->vf04(&fields, p->id);
                fields.SetStatus(p->debugError);
                p->Invoke(&fields);
            }
            else
            {
                DAT_00C1D9E8->Printf(0, "TID %i --- ignoring debug error override, err=%i\n", p->id, p->debugError);
            }
            FUN_00425060(p);
        }
    }
}

// Splits a base64 payload into queued packets of the configured fragment size.
// FUNCTION: 0x00429C00
int TransactorImpl::FUN_00429C00(TxnPacket *input)
{
    unsigned length = input->GetLength();
    unsigned encoded = ((length + 2) / 3) * 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    char *buf = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(encoded + 1, 0));
    if (input->HasChunks())
    {
        memset(buf, 0, encoded + 1);
        input->FormatDebugString(buf, encoded + 1);
    }
    else
        DirtySDK::Base64Encode(length, reinterpret_cast<const unsigned char *>(input->GetData()), buf);
    TxnPacket fragment(*input);
    fragment.SetFlags(transactionTransport->vf18(&fragment, 1, 1));
    unsigned size = static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters())
                        ->GetPacketFragmentationSize();
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    char *text = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
    fragment.AttachBuffer(text, size);
    unsigned pos = 0;
    unsigned limit = size - 32;
    encoded = ((length + 2) / 3) * 4;
    while (pos < encoded)
    {
        unsigned remaining = encoded - pos;
        char *part = pos + buf;
        unsigned n = remaining > limit ? limit : remaining;
        char saved = part[n];
        part[n] = 0;
        *text = 0;
        fragment.SetNumber("size", encoded);
        fragment.SetString("data", part);
        unsigned len = strlen(fragment.GetData()) + 1;
        void *mem = list.Append(len + sizeof(fragment));
        TxnPacket *queued = static_cast<TxnPacket *>(mem);
        *queued = fragment;
        char *data = static_cast<char *>(mem) + sizeof(TxnPacket);
        queued->AttachBuffer(data);
        strncpy(data, fragment.GetData(), len);
        part[n] = saved;
        pos += n;
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(buf, 0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(text, 0);
    return 0;
}

static __forceinline bool Valid(const FeslCallback &cb)
{
    return cb.prefix.dispatchThunk || cb.prefix.callbackFunction;
}

static __forceinline void Dispatch(FeslCallback cb, TxnPacket *data, const void *bytes, unsigned size)
{
    Fesl::MemberCallback mcb;
    memcpy(&mcb, &cb, sizeof(mcb));
    if (mcb.statusDispatch)
        mcb.statusDispatch(&mcb, data, bytes, size);
    else if (mcb.storage.statusPlain)
        mcb.storage.statusPlain(data, bytes, size);
}

static __forceinline void Dispatch(FeslCallback cb, TxnPacket *data, int arg)
{
    Fesl::MemberCallback mcb;
    memcpy(&mcb, &cb, sizeof(mcb));
    if (mcb.packetDispatch)
        mcb.packetDispatch(&mcb, data, arg);
    else if (mcb.storage.packetPlain)
        mcb.storage.packetPlain(data, arg);
}

// Handles a request timeout and dispatches its callback if present.
// FUNCTION: 0x00429F00
void TransactorImpl::FUN_00429F00(Fesl::PendingTransaction *transaction, int status)
{
    if (transaction)
    {
        if (transaction->response)
        {
            DAT_00C1D9E8->Printf(0, "TID %i --- timeout of Block request\n", transaction->id);
            transaction->response->SetStatus(status);
            transaction->state = 2;
            return;
        }
        if (transaction->callback.dispatch ? 1 : (int)transaction->callback.storage.words[0])
        {
            {
                char buffer[0x100];
                Fesl::TxnPacket fields(buffer, 0x100);
                DAT_00C1D9E8->Printf(0, "TID %i --- timeout of Nonblock request\n", transaction->id);
                transactionTransport->vf04(&fields, transaction->id);
                fields.SetStatus(status);
                transaction->Invoke(&fields);
            }
            FUN_00425060(transaction);
            return;
        }
        DAT_00C1D9E8->Printf(0, "TID %i --- ignored timeout\n", transaction->id);
        FUN_00425060(transaction);
    }
}

// FUNCTION: 0x0042E390
void TransactorImpl::CancelByOwner(const void *owner)
{
    int count = transactions.size();
    if (count)
    {
        for (int i = 0; i != count; ++i)
        {
            Fesl::PendingTransaction *transaction = &transactions[i];
            if (transaction->callback.receiver == owner)
            {
                DAT_00C1D9E8->Printf(0x100, "canceling transaction %i due to object deletion.\n", transaction->id);
                FUN_00429F00(transaction, -104);
            }
        }
    }
}

// Deletes the notifier, clears the list, and destroys the transaction array.
// From src/ThirdParty_Fesl/0x0042EFF0_FUN_0042EFF0.cpp
// FUNCTION: 0x0042EFF0
TransactorImpl::~TransactorImpl()
{
    delete stateNotifier;
    stateNotifier = 0;
    list.Clear();
}

// Dispatches pending error callbacks, advances the transport, and retries the front queued packet.
// FUNCTION: 0x0042F4C0
void TransactorImpl::Idle(int now)
{
    if (submittedTransactionCount > 0)
        FUN_004250D0();

    ErrorCase rec;
    memset(&rec.statusCallback.prefix.callbackFunction, 0,
           sizeof(FeslCallback) - offsetof(FeslCallback, prefix.callbackFunction));
    memset(&rec.callback.prefix.callbackFunction, 0,
           sizeof(FeslCallback) - offsetof(FeslCallback, prefix.callbackFunction));
    rec.statusCallback.prefix.dispatchThunk = 0;
    rec.statusCallback.prefix.callbackObject = 0;
    rec.callback.prefix.dispatchThunk = 0;
    rec.callback.prefix.callbackObject = 0;
    rec.code = 0;
    rec.payload[0] = 0;
    rec.statusCallbackContext = 0;
    rec.size = 0;
    while (errors.Pop(&rec))
    {
        TxnPacket data;
        data.SetStatus(rec.code);
        if (Valid(rec.callback))
            Dispatch(rec.callback, &data, rec.payload, rec.size);
        else if (Valid(rec.statusCallback))
            Dispatch(rec.statusCallback, &data, rec.statusCallbackContext);
    }

    transport->Update(now);
    if (deadline && static_cast<unsigned>(now) >= deadline)
        FUN_0042A010(now);

    Fesl::IntrusiveList &queue = list;
    if (list.Size())
    {
        TxnPacket *packet = static_cast<TxnPacket *>(queue.Front());
        if (!FUN_0042F420(packet, "->Q", transport))
        {
            queue.PopFront();
            return;
        }
        DAT_00C1D9E8->Write("Queued packet missed from congestion, will try next idle.\n");
    }
}

// Initializes the transactor's 32 handler slots and fills its transaction array to the configured count.
// FUNCTION: 0x0042FA30
TransactorImpl::TransactorImpl(ServiceHubImpl *hub)
{
    owner = hub;
    lastIdentifier = 0;
    activeTransaction = 0;
    slotCount = 0;
    deadline = 0;
    submittedTransactionCount = 0;
    transport = 0;
    transactionTransport = 0;

    const Fesl::FrameworkParameters *parameters =
        static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned count = parameters->GetMaxDefaultSimultaneousTxnCount();
    transactions.reserve(count);
    if (count > 0)
    {
        do
        {
            transactions.push_back();
            --count;
        } while (count);
    }

    stateNotifier = Fesl::FUN_00423620();
    dispatchDepth = 0;
}

// Reuses or appends an outbound transaction slot and assigns it a new identifier.
// FUNCTION: 0x0042FC80
Fesl::PendingTransaction *TransactorImpl::FUN_0042FC80()
{
    Fesl::PendingTransaction *result = 0;
    TransactorImpl::Transactions *v = &transactions;
    unsigned n = v->mpEnd - v->mpBegin;
    for (unsigned i = 0; i < n; ++i)
    {
        Fesl::PendingTransaction *p = &transactions.mpBegin[i];
        if (!p->id)
        {
            ClearPendingTransaction(p);
            result = p;
            break;
        }
    }
    if (!result)
    {
        v->push_back();
        result = transactions.mpEnd - 1;
        const Fesl::FrameworkParameters *params =
            static_cast<const Fesl::FrameworkParameters *>(DAT_00C1DA08->GetFrameworkParameters());
        Fesl::Debug *log = DAT_00C1D9E8;
        unsigned count = v->mpEnd - v->mpBegin;
        log->Printf(0x100,
                    "Warning: You currently have %d simultaneous outbound transactions, "
                    "but TitleParameters::GetDefaultMaxSimultaneousTransactionCount() is "
                    "only %d.  "
                    "You should bump up the count in TitleParameters.\n\n",
                    count, params->GetMaxDefaultSimultaneousTxnCount());
    }
    unsigned identifier = ++lastIdentifier;
    result->state = 0;
    result->id = identifier;
    return result;
}

// From src/ThirdParty_Fesl/0x00430840_TransactorImpl_Nonblock.cpp
// FUNCTION: 0x00430840
void TransactorImpl::Nonblock(Fesl::TxnPacket *request, const Fesl::MemberCallback *callback, const void *payload,
                              unsigned size, int timeout)
{
    if (!callback->dispatch && !callback->storage.words[0])
    {
        Send(request);
        return;
    }

    volatile unsigned length = size;
    if (size > 16)
    {
        length = 16;
        DAT_00C1D9E8->Printf(0,
                             "TransactorImpl::Nonblock exceeded max payload size, "
                             "payload truncated from %d down to %d bytes\n",
                             size, 16);
    }
    const FeslCallback &queued = *reinterpret_cast<const FeslCallback *>(callback);
    if (request->GetStatusValue())
    {
        errors.AddNewErrorCase(-0x67, queued, payload, length);
        return;
    }

    int owner = request->GetUnk28();
    if (owner != stateNotifier->GetValue())
    {
        errors.AddNewErrorCase(-0x69, queued, payload, length);
    }
    else
    {
        Fesl::PendingTransaction *transaction = FUN_0042FC80();
        FUN_004209F0(transaction, timeout);
        transaction->statusCallback = *callback;
        transaction->payloadSize = length;
        memcpy(transaction->payload, payload, transaction->payloadSize);
        transaction->state = 1;

        transactionTransport->vf04(request, transaction->id);
        request->SetUnk24(transaction->id);
        request->SetFlags(transactionTransport->vf18(request, 1, 0));

        transaction->debugError =
            Fesl::FUN_00425C00()->vf24(request, transactionTransport->vf14(DAT_00C1D9E4, request));
        if (!transaction->debugError)
        {
            if (FUN_0042FB90(request, "->N"))
                errors.AddNewErrorCase(-0x6f, queued, payload, length);
        }
        else
        {
            ++submittedTransactionCount;
            return;
        }
    }
    _ReadWriteBarrier();
}

// From src/ThirdParty_Fesl/0x00430A30_FUN_00430A30.cpp
// FUNCTION: 0x00430A30
int TransactorImpl::SendResponse(Fesl::TxnPacket *request)
{
    if (request->GetStatusValue())
        return -103;
    Fesl::ConnectionStateNotifier *a = stateNotifier;
    Fesl::TxnPacket *r = request;
    int id = r->GetUnk28();
    int actual = a->GetValue();
    if (id != actual)
        return -105;
    transactionTransport->vf04(request, request->GetUnk24());
    request->SetFlags(transactionTransport->vf18(request, 0, 0));
    _ReadWriteBarrier();
    Fesl::TxnPacket *saved = request;
    (Fesl::TxnPacket *volatile &)request = 0;
    Fesl::NullLogger *logger = Fesl::NullLogger::GetInstance();
    if (!logger->vf24(saved, transactionTransport->vf14(DAT_00C1D9E4, saved)))
        return FUN_0042FB90(saved, "->R");
    ++submittedTransactionCount;
    return (int)request;
}

// ~TransactorImpl inlines the interface destructor, so its vftable and scalar deleting destructor come from here.
// FUNCTION: 0x00423180 Fesl::Transactor::`scalar deleting destructor'
// FUNCTION: 0x0042FB40 TransactorImpl::`scalar deleting destructor'
