// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/FeslUnknown_0041CD10.h"
#include "Fesl/FeslUnknown_00426370.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/TxnPacket.h"
#include "TransactorImpl.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/Util.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>

// From src/ThirdParty_Fesl/0x00424CE0_FUN_00424CE0.cpp
// Accumulates decoded data and forwards a completed message.
// FUNCTION: 0x00424CE0
bool TransactorImpl::FUN_00424CE0(Fesl::TxnPacket *msg, Fesl::PendingTransaction *req)
{
    Fesl::TransactionPayload *b = req->block;
    if (!b)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *p = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TransactionPayload), 0)
                               : malloc(sizeof(Fesl::TransactionPayload));
        b = p ? new (p) Fesl::TransactionPayload : 0;
        req->block = b;
        b->expectedSize = transactionTransport->vf24(reinterpret_cast<int>(msg));
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        b->data = DAT_00C1D9E0->vf07_Allocate(b->expectedSize + 4, 1);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned capacity = msg->capacity;
    char *text = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(capacity, 0));
    capacity = *reinterpret_cast<volatile unsigned *>(&msg->capacity);
    unsigned char *field = msg->Find("data");
    if (field)
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(text), capacity,
                                    reinterpret_cast<unsigned char *>(const_cast<char *>("")));
    else
        *text = 0;
    unsigned len = strlen(text);
    DirtySDK::Base64Decode(len, text, static_cast<char *>(b->data) + b->size);
    b->size += (len >> 2) * 3;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(text, 0);
    if (b->size < static_cast<unsigned>(b->expectedSize))
        return false;
    Fesl::FeslAriesPacket result(msg->messageType, msg->flags & 0xdfffffff);
    result.payload = static_cast<const char *>(b->data);
    result.size = b->expectedSize;
    result.fields.address = msg->value.address;
    result.fields.port = msg->value.port;
    OnPacket(&result);
    return true;
}

// From src/ThirdParty_Fesl/0x00426370_FUN_00426370.cpp
// FUNCTION: 0x00426370
Fesl::AchievementDefPacket::AchievementDefPacket()
{
    group[0] = 0;
    id = -1;
    key[0] = 0;
}
