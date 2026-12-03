// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ErrorQueue.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/TheaterService.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}


namespace Fesl
{

} // namespace Fesl

// Runs each deferred call that has a callback, then empties the list.
// FUNCTION: 0x00428900
void ServiceHubImpl::FUN_00428900()
{
    DeferredCall *end = unk104.end();
    for (DeferredCall *p = unk104.begin(); p != end; ++p)
    {
        if (p->callback)
        {
            p->data = p->payload;
            p->callback(p);
        }
    }
    unk104.clear();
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

// Clears the ten error cases and marks the queue empty.
// FUNCTION: 0x0042A0F0
ErrorQueue::ErrorQueue()
{
    ErrorCase *errorCase = cases;
    int count = 9;
    do
    {
        errorCase->statusCallback.Clear();
        errorCase->callback.Clear();
        errorCase->code = 0;
        errorCase->payload[0] = 0;
        errorCase->statusCallbackContext = 0;
        errorCase->size = 0;
        ++errorCase;
        --count;
    } while (count >= 0);
    this->count = -1;
}
