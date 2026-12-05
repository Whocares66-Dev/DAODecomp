// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include "TransactorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "DirtySDK/Util.h"
#include <new>
#include <string.h>
#include <stdio.h>
#include <EASTL/memory.h>
#include "ServiceHubImpl.h"
#include "Fesl/PendingTransaction.h"
#include "DirtySDK/TagField.h"
#include "Fesl/TxnService.h"
#include <stdlib.h>
#include "Fesl/MemberCallback.h"

Fesl::HandlerKey DAT_00BF17C8 = {"", 0, 0};

Fesl::HandlerKey DAT_00BF172C = {"", 0, 0};

Fesl::HandlerKey DAT_00BF1738 = {"", 0, 0};

Fesl::HandlerKey DAT_00BF1744 = {"", 0, 0};

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
}

namespace Fesl
{
extern HandlerKey g_chunkCmdGetNextChunk;
} // namespace Fesl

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
        b->expectedSize = transactionTransport->vf24(msg);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        b->data = DAT_00C1D9E0->vf07_Allocate(b->expectedSize + 4, 1);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned capacity = msg->capacity;
    char *text = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(capacity, 0));
    capacity = *reinterpret_cast<volatile unsigned *>(&msg->capacity);
    const char *field = msg->Find("data");
    if (field)
        DirtySDK::TagFieldGetString(field, text, capacity, "");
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

// FUNCTION: 0x00424EC0
void TransactorImpl::SendRaw(Fesl::TxnPacket *request, void(__cdecl *callback)(void *, FeslHandler *), void *context,
                             unsigned timeout)
{
    Fesl::MemberCallback cb(callback);
    SendWithCallback(request, cb, context, timeout);
}

// FUNCTION: 0x00424F10
int TransactorImpl::FUN_00424F10(const Fesl::TxnPacket &other)
{
    unsigned length = strlen(other.GetData()) + 1;
    Fesl::TxnPacket *copy = static_cast<Fesl::TxnPacket *>(list.Append(length + sizeof(Fesl::TxnPacket)));
    *copy = other;
    char *text = reinterpret_cast<char *>(copy + 1);
    copy->AttachBuffer(text);
    strncpy(text, other.GetData(), length);
    return 0;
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

typedef eastl::generic_iterator<Fesl::PendingTransaction *, void> TransactionIterator;

// Copies a range of pending transactions into uninitialized storage.
// FUNCTION: 0x00425BC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<Fesl::PendingTransaction *>>
template TransactionIterator eastl::uninitialized_copy_impl<TransactionIterator, TransactionIterator>(
    TransactionIterator, TransactionIterator, TransactionIterator, eastl::false_type);
