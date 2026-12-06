// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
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
#include "Fesl/PendingTransaction.h"
#include <stdlib.h>
#include "Fesl/FeslUnknown_0042A320.h"

using Fesl::TxnPacket;

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
}

__forceinline bool Fesl::TxnPacket::HasChunks() const
{
    return first != 0 && first != last;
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

inline void *Fesl::IntrusiveList::Append(unsigned bytes)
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
