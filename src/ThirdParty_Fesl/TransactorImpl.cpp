// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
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
extern Fesl::FeslUnknown_00420780 DAT_00BF175C;
extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;
extern Fesl::FeslUnknown_00420780 DAT_00BF17C8;
extern Fesl::FeslUnknown_00420780 DAT_00BF172C;
extern Fesl::FeslUnknown_00420780 DAT_00BF1738;
extern Fesl::FeslUnknown_00420780 DAT_00BF1744;

using Fesl::TxnPacket;
extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::TitleParametersImpl *DAT_00C1DA08;
int FUN_0042F420(TxnPacket *packet, const char *direction, Fesl::AriesConnection *transport);

__forceinline Fesl::TxnPacket::TxnPacket()
{
    data = 0;
    length = 0;
    capacity = 0;
    unk24 = 0;
    status = 0;
    unk1C = 0;
    messageType = 0;
    unk28 = 4;
    unk2C = 0;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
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
    unk33C0->FUN_00423500(3, 0);
}

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void TransactorImpl::OnClosed()
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    logger->Write("conn broken\n");
    unk33C0->FUN_00423500(0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// Logs a connection error and forwards it to the connection state listeners.
// FUNCTION: 0x00420880
void TransactorImpl::OnError(int error)
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    int local = error;
    logger->Printf(0, "conn err %d\n", error);
    unk33C0->FUN_00423500(0, &local);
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
TransactorImpl::Slot *TransactorImpl::FUN_004209A0(Fesl::FeslUnknown_00420780 *value)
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
            if (record->used && value->FUN_00420780(record->key))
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
    transaction->unk50 = now + delay;
    if (!deadline || transaction->unk50 < deadline)
        deadline = transaction->unk50;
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
        unsigned char *field = fields->Find("TXN");
        if (field)
            DirtySDK::TagFieldGetString(field, (unsigned char *)txn, 32, (unsigned char *)"");
        else
            txn[0] = 0;
        DAT_00C1D9E8->Printf(0, "Received serviceless TXN: %s\n", txn);
        return false;
    }
    Fesl::FeslUnknown_00420780 *command = reinterpret_cast<Fesl::FeslUnknown_00420780 *>(service->vf04(fields));
    if (command)
    {
        Slot *slot;
        if (command->FUN_00420780(DAT_00BF175C))
        {
            char chunkTxn[32] = {0};
            fields->GetString("chunkTxn", (unsigned char *)chunkTxn, 32);
            slot = FUN_00424A80(chunkTxn);
        }
        else
            slot = FUN_004209A0(command);
        if (slot)
        {
            ++dispatchDepth;
            slot->callback.FUN_004213E0(fields, slot->context);
            --dispatchDepth;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00424EC0
void TransactorImpl::FUN_00424EC0(int a, int b, int c, int d)
{
    Fesl::MemberCallback callback(reinterpret_cast<Fesl::MemberCallback::PlainCallback>(b));
    FUN_004305B0(reinterpret_cast<Fesl::TxnPacket *>(a), callback, reinterpret_cast<void *>(c), d);
}

// Registers a plain callback for a legacy command through virtual slot 6.
// FUNCTION: 0x00424F80
void TransactorImpl::FUN_00424F80(const Fesl::LegacyCommand *command, void(__cdecl *callback)(void *, void *),
                                  void *context)
{
    Fesl::MemberCallback descriptor(reinterpret_cast<Fesl::MemberCallback::PlainCallback>(callback));
    FUN_00424FC0(reinterpret_cast<Fesl::FeslUnknown_00420780 *>(const_cast<Fesl::LegacyCommand *>(command)),
                 reinterpret_cast<const int *>(&descriptor), reinterpret_cast<int>(context));
}

// FUNCTION: 0x00424FC0
void TransactorImpl::FUN_00424FC0(Fesl::FeslUnknown_00420780 *key, const int *data, int value)
{
    Slot *slot = FUN_004209A0(key);
    if (!slot)
        slot = FUN_00420960();
    slot->key = *key;
    slot->callback = *reinterpret_cast<const Fesl::MemberCallback *>(data);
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
                unsigned char buffer[256];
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
        input->FUN_00424530(buf, encoded + 1);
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
        TxnPacket *queued = static_cast<TxnPacket *>(list.Append(len + sizeof(fragment)));
        *queued = fragment;
        char *data = reinterpret_cast<char *>(queued + 1);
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
    typedef void(__cdecl * Member)(FeslCallback *, TxnPacket *, const void *, unsigned);
    typedef void(__cdecl * Plain)(TxnPacket *, const void *, unsigned);
    if (cb.prefix.dispatchThunk)
        reinterpret_cast<Member>(cb.prefix.dispatchThunk)(&cb, data, bytes, size);
    else if (cb.prefix.callbackFunction)
        reinterpret_cast<Plain>(cb.prefix.callbackFunction)(data, bytes, size);
}

static __forceinline void Dispatch(FeslCallback cb, TxnPacket *data, int arg)
{
    typedef void(__cdecl * Member)(FeslCallback *, TxnPacket *, int);
    typedef void(__cdecl * Plain)(TxnPacket *, int);
    if (cb.prefix.dispatchThunk)
        reinterpret_cast<Member>(cb.prefix.dispatchThunk)(&cb, data, arg);
    else if (cb.prefix.callbackFunction)
        reinterpret_cast<Plain>(cb.prefix.callbackFunction)(data, arg);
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
                unsigned char buffer[0x100];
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
void TransactorImpl::FUN_0042E390(const void *owner)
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
    delete unk33C0;
    unk33C0 = 0;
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
    while (errors.FUN_00420E70(&rec))
    {
        TxnPacket data;
        data.SetStatus(rec.code);
        if (Valid(rec.callback))
            Dispatch(rec.callback, &data, rec.payload, rec.size);
        else if (Valid(rec.statusCallback))
            Dispatch(rec.statusCallback, &data, rec.statusCallbackContext);
    }

    transport->FUN_00426B80(now);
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

// From src/ThirdParty_Fesl/0x00430840_TransactorImpl_Nonblock.cpp
// FUNCTION: 0x00430840
void TransactorImpl::Nonblock(Fesl::TxnPacket *request, const Fesl::MemberCallback *callback, const void *payload,
                              unsigned size, int timeout)
{
    if (!callback->dispatch && !callback->storage.words[0])
    {
        FUN_00430720(request);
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
    if (owner != unk33C0->GetValue())
    {
        errors.AddNewErrorCase(-0x69, queued, payload, length);
    }
    else
    {
        Fesl::PendingTransaction *transaction = FUN_0042FC80();
        FUN_004209F0(transaction, timeout);
        transaction->statusCallback = *callback;
        transaction->unk4C = length;
        memcpy(transaction->payload, payload, transaction->unk4C);
        transaction->state = 1;

        transactionTransport->vf04(request, transaction->id);
        request->SetUnk24(transaction->id);
        request->SetFlags(transactionTransport->vf18(request, 1, 0));

        transaction->debugError = Fesl::FUN_00425C00()->vf24(
            reinterpret_cast<int>(request), reinterpret_cast<int>(transactionTransport->vf14(DAT_00C1D9E4, request)));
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
int TransactorImpl::FUN_00430A30(Fesl::TxnPacket *request)
{
    if (request->GetStatusValue())
        return -103;
    Fesl::ConnectionStateNotifier *a = unk33C0;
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
    Fesl::FeslUnknown_0041CB10 *logger = Fesl::FeslUnknown_0041CB10::GetInstance();
    if (!logger->vf24(reinterpret_cast<int>(saved),
                      reinterpret_cast<int>(transactionTransport->vf14(DAT_00C1D9E4, saved))))
        return FUN_0042FB90(saved, "->R");
    ++submittedTransactionCount;
    return (int)request;
}

// ~TransactorImpl inlines the interface destructor, so its vftable and scalar deleting destructor come from here.
// FUNCTION: 0x00423180 Fesl::Transactor::`scalar deleting destructor'
// FUNCTION: 0x0042FB40 TransactorImpl::`scalar deleting destructor'
