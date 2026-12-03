// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "TransactorImpl.h"
#include <stdio.h>
#include <string.h>

typedef TransactorImpl::Transactions::base_type TransactionVector;
template <> void TransactionVector::push_back();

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

// From src/ThirdParty_Fesl/0x0042FC80_FUN_0042FC80.cpp
// Reuses or appends an outbound transaction slot and assigns it a new
// identifier.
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
