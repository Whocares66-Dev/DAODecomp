// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include "TransactorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/FrameworkParameters.h"
#include "DirtySDK/Util.h"
#include <ctype.h>
#include <new>
#include <string.h>
#include <stdio.h>
#include <EASTL/memory.h>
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
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/FeslUnknown_0042A320.h"

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

using Fesl::TxnPacket;

typedef TransactorImpl::Transactions::base_type TransactionVector;

typedef eastl::VectorBase<Fesl::PendingTransaction, TransactorImpl::Transactions::fixed_allocator_type>
    TransactionVectorBase;

template <> void TransactionVector::DoDestroyValues(value_type *first, value_type *last);

template <> Fesl::PendingTransaction *TransactionVectorBase::DoAllocate(size_type n);

template <> void TransactionVectorBase::DoFree(Fesl::PendingTransaction *p, size_type n);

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

// ~TransactorImpl inlines the interface destructor, so its vftable and scalar deleting destructor come from here.
// FUNCTION: 0x00423180 Fesl::Transactor::`scalar deleting destructor'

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

static __forceinline Fesl::PendingTransaction *FindPendingTransaction(TransactorImpl *self, int value)
{
    unsigned count = self->transactions.end() - self->transactions.begin();
    unsigned i = 0;
    if (count)
    {
        _ReadBarrier();
        Fesl::PendingTransaction *start = self->transactions.begin();
        do
        {
            Fesl::PendingTransaction *p = start + i;
            if (p->id == value)
                return p;
            ++i;
        } while (i < count);
    }
    return 0;
}

// FUNCTION: 0x0042E340
void TransactorImpl::FUN_0042E340(int value)
{
    FUN_00429F00(FindPendingTransaction(this, value), -0x68);
}

template <class T> __forceinline const T &maxval(const T &a, const T &b)
{
    return a < b ? b : a;
}

static __forceinline char *copyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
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

struct Wrapper
{
    char *begin;
    char *end;
    char *limit;
    char *unkC;
    char *initial;
    Wrapper *AppendRange(const char *first, const char *last);
    void Append(const char *);
};

// FUNCTION: 0x0042E6E0
Wrapper *Wrapper::AppendRange(const char *first, const char *last)
{
    if (first != last)
    {
        size_t count = last - first;
        size_t length = end - begin;
        size_t capacity = limit - begin - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t n = maxval(grown, needed) + 1;
            char *dst = static_cast<char *>(reinterpret_cast<Fesl::CharBuffer *>(this)->Allocate(n));
            char *newEnd = copyRange(begin, end, dst);
            newEnd = copyRange(first, last, newEnd);
            *newEnd = 0;
            int oldcapacity = limit - begin;
            if (oldcapacity > 1)
                reinterpret_cast<Fesl::IntVector *>(this)->Deallocate(reinterpret_cast<int *>(begin), oldcapacity);
            begin = dst;
            end = newEnd;
            limit = dst + n;
        }
        else
        {
            copyRange(first + 1, last, end + 1);
            end[count] = 0;
            *end = *first;
            end += count;
        }
    }
    return this;
}

// FUNCTION: 0x0042ECE0
void Wrapper::Append(const char *s)
{
    AppendRange(s, s + strlen(s));
}

// FUNCTION: 0x0042ED10 eastl::vector<Fesl::PendingTransaction, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::~vector
template TransactionVector::~vector();

// FUNCTION: 0x0042ED70 eastl::vector<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::reserve
template void TransactionVector::reserve(TransactionVector::size_type count);

// FUNCTION: 0x0042EE30 eastl::vector<Fesl::PendingTransaction, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::DoInsertValue
template void TransactionVector::DoInsertValue(iterator position, const value_type &value);

// Deletes the notifier, clears the list, and destroys the transaction array.
// From src/ThirdParty_Fesl/0x0042EFF0_FUN_0042EFF0.cpp
// FUNCTION: 0x0042EFF0
TransactorImpl::~TransactorImpl()
{
    delete stateNotifier;
    stateNotifier = 0;
    list.Clear();
}

struct Buffers
{
    int lineData[64];
    int tempData[96];
};

// FUNCTION: 0x0042F070
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *prefix)
{
    if (!DAT_00C1D9E8 || !DAT_00C1D9E8->HasOutputCallback())
        return;
    struct
    {
        Wrapper w;
        Buffers b;
    } local;
    local.w.initial = ((char *)local.b.lineData);
    local.w.end = ((char *)local.b.lineData);
    local.w.begin = ((char *)local.b.lineData);
    local.w.limit = ((char *)local.b.tempData);
    ((char *)local.b.lineData)[0] = 0;
    if (prefix)
    {
        sprintf(((char *)local.b.tempData), "%s ", prefix);
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype & 0x80000000)
    {
        if (packet->subtype & 0x40000000)
            local.w.Append("req ");
        else
            local.w.Append("res ");
    }
    char a = (char)((int)packet->type >> 24), c = (char)((int)packet->type >> 16), d = (char)((int)packet->type >> 8),
         e = (char)packet->type;
    if (isprint(a) && isprint(c) && isprint(d) && isprint(e))
    {
        sprintf(((char *)local.b.tempData), "%c%c%c%c ", a, c, d, e);
        local.w.Append(((char *)local.b.tempData));
    }
    else
    {
        sprintf(((char *)local.b.tempData), "0x%02x%02x%02x%02x ", a, c, d, e);
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype)
    {
        sprintf(((char *)local.b.tempData), "0x%08x ", packet->subtype);
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    local.w.AppendRange("{", "{" + 1);
    unsigned char *p = (unsigned char *)packet->payload;
    unsigned char *value = (unsigned char *)(((char *)local.b.tempData) + 256);
    bool first = true;
    int n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    while (n)
    {
        sprintf(((char *)local.b.tempData), "%s%.127s", first ? "" : ", ", value);
        if ((unsigned)(local.w.end - local.w.begin + strlen(((char *)local.b.tempData))) >=
            (unsigned)(local.w.limit - local.w.begin - 1))
        {
            DAT_00C1D9E8->Write(local.w.begin);
            if (local.w.begin != local.w.end)
            {
                *local.w.begin = 0;
                local.w.end = local.w.begin;
            }
        }
        local.w.AppendRange(((char *)local.b.tempData),
                            ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
        p += n;
        if (*p == '\n')
        {
            ++p;
            first = false;
        }
        else
            first = true;
        n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    }
    local.w.AppendRange("}\n", "}\n" + 2);
    DAT_00C1D9E8->Write(local.w.begin);
    if (local.w.limit - local.w.begin > 1)
    {
        char *allocated = local.w.begin;
        if (allocated && allocated != local.w.initial)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(allocated, 0);
            else
                free(allocated);
        }
    }
}

// Logs and sends one request through the transport, then frees the packet's payload.
// FUNCTION: 0x0042F420
int FUN_0042F420(Fesl::TxnPacket *request, const char *direction, Fesl::AriesConnection *transport)
{
    Fesl::FeslAriesPacket packet;
    unsigned char allocated = Fesl::FUN_004208C0(&packet, request);
    FUN_0042F070(&packet, direction);
    int result = transport->Send(&packet);
    if (allocated)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(const_cast<char *>(packet.payload), 2);
    }
    return result;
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

// FUNCTION: 0x0042F740 eastl::vector<Fesl::PendingTransaction, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::push_back
template void TransactionVector::push_back();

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

// FUNCTION: 0x0042FB40 TransactorImpl::`scalar deleting destructor'

// FUNCTION: 0x0042FB90
int TransactorImpl::FUN_0042FB90(Fesl::TxnPacket *obj, const char *arg)
{
    if (transactionTransport->vf28(obj))
    {
        Fesl::FeslAriesPacket data;
        unsigned char allocated = Fesl::FUN_004208C0(&data, obj);
        FUN_0042F070(&data, arg);
        if (allocated)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            DAT_00C1D9E0->vf08_Free(const_cast<char *>(data.payload), 2);
        }
        return FUN_00429C00(obj);
    }
    if (list.Size())
        return FUN_00424F10(*obj);
    if (FUN_0042F420(obj, arg, transport) < 0)
        return FUN_00424F10(*obj);
    return 0;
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

// FUNCTION: 0x0042FD90
void Fesl::IntVector::FUN_0042FD90(int *position, const int &value)
{
    if (last != end)
    {
        const int *source = &value;
        if (&value >= position && &value < last)
            source = &value + 1;
        if (last)
            *last = last[-1];

        int *previous = last - 1;
        int count = previous - position;
        memmove(last - count, position, (char *)previous - (char *)position);
        *position = *source;
        ++last;
    }
    else
    {
        int capacity = last - first;
        if (capacity)
            capacity *= 2;
        else
            capacity = 1;

        int *storage = FUN_0042A320(capacity);
        int bytes = (char *)position - (char *)first;
        int *dest = (int *)memmove(storage, first, bytes) + (bytes >> 2);
        if (dest)
            *dest = value;
        bytes = (char *)last - (char *)position;
        dest = (int *)memmove(dest + 1, position, bytes) + (bytes >> 2);

        Deallocate(first, end - first);
        last = dest;
        first = storage;
        end = storage + capacity;
    }
}

void Fesl::IntVector::Deallocate(int *storage, int capacity)
{
    if (storage)
        allocator.deallocate(storage, capacity * sizeof(int));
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
