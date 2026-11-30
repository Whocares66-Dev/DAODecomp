// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "TransactorImpl.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include "Fesl/TitleParameters.h"
#include "Fesl/FeslUnknown_0041CBB0.h"
#include "DirtySDK/Util.h"
#include <string.h>
#include <stdio.h>

using Fesl::FeslUnknown_0041F960;
extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::TitleParameters *DAT_00C1DA08;
int FUN_0042F420(FeslUnknown_0041F960 *packet, const char *direction, Fesl::FeslUnknown_00426A80 *transport);

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::FeslUnknown_0041F960::FeslUnknown_0041F960()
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

__forceinline Fesl::FeslUnknown_0041F960::~FeslUnknown_0041F960()
{
    FUN_0041F960();
}

__forceinline bool Fesl::FeslUnknown_0041F960::HasChunks() const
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

// Splits a base64 payload into queued packets of the configured fragment size.
// FUNCTION: 0x00429C00
int TransactorImpl::FUN_00429C00(FeslUnknown_0041F960 *input)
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
    FeslUnknown_0041F960 fragment(*input);
    fragment.SetFlags(transactionTransport->vf18(&fragment, 1, 1));
    unsigned size = static_cast<const Fesl::FeslUnknown_0041CBB0 *>(DAT_00C1DA08->GetFrameworkParameters())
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
        fragment.FUN_00424580("size", encoded);
        fragment.FUN_00424690("data", part);
        unsigned len = strlen(fragment.GetData()) + 1;
        FeslUnknown_0041F960 *queued = static_cast<FeslUnknown_0041F960 *>(list.Append(len + sizeof(fragment)));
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

static __forceinline void Dispatch(FeslCallback cb, FeslUnknown_0041F960 *data, const void *bytes, unsigned size)
{
    typedef void(__cdecl * Member)(FeslCallback *, FeslUnknown_0041F960 *, const void *, unsigned);
    typedef void(__cdecl * Plain)(FeslUnknown_0041F960 *, const void *, unsigned);
    if (cb.prefix.dispatchThunk)
        reinterpret_cast<Member>(cb.prefix.dispatchThunk)(&cb, data, bytes, size);
    else if (cb.prefix.callbackFunction)
        reinterpret_cast<Plain>(cb.prefix.callbackFunction)(data, bytes, size);
}

static __forceinline void Dispatch(FeslCallback cb, FeslUnknown_0041F960 *data, int arg)
{
    typedef void(__cdecl * Member)(FeslCallback *, FeslUnknown_0041F960 *, int);
    typedef void(__cdecl * Plain)(FeslUnknown_0041F960 *, int);
    if (cb.prefix.dispatchThunk)
        reinterpret_cast<Member>(cb.prefix.dispatchThunk)(&cb, data, arg);
    else if (cb.prefix.callbackFunction)
        reinterpret_cast<Plain>(cb.prefix.callbackFunction)(data, arg);
}

// Dispatches pending error callbacks, advances the transport, and retries the front queued packet.
// FUNCTION: 0x0042F4C0
void TransactorImpl::vf04(int now)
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
        FeslUnknown_0041F960 data;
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
        FeslUnknown_0041F960 *packet = static_cast<FeslUnknown_0041F960 *>(queue.Front());
        if (!FUN_0042F420(packet, "->Q", transport))
        {
            queue.PopFront();
            return;
        }
        DAT_00C1D9E8->Write("Queued packet missed from congestion, will try next idle.\n");
    }
}
