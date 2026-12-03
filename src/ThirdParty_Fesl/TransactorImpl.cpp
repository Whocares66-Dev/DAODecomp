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
