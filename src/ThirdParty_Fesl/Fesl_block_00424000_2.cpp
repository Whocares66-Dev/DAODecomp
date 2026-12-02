// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include <string.h>
#include "DirtySDK/TagField.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00420960.h"
#include "Fesl/FeslUnknown_00422640.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "TransactorImpl.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::FeslUnknown_00420780 DAT_00BF175C;

// Dispatches a transaction to its registered handler.
// FUNCTION: 0x00424B90
bool TransactorImpl::FUN_00424B90(Fesl::FeslUnknown_0041F960 *fields)
{
    Fesl::FeslUnknown_00431180 *service = transactionTransport->vf14(owner, fields);
    if (!service)
    {
        char txn[32] = {0};
        unsigned char *field = fields->FUN_0041FC40("TXN");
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
            fields->FUN_0041FDE0("chunkTxn", (unsigned char *)chunkTxn, 32);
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

// Returns the pending transaction with the given id, or null.
// FUNCTION: 0x00425020
Fesl::FeslUnknown_00422640 *TransactorImpl::FUN_00425020(int id)
{
    unsigned count = transactionsEnd - transactionsBegin;
    unsigned i = 0;
    if (count != 0)
    {
        Fesl::FeslUnknown_00422640 *p = (Fesl::FeslUnknown_00422640 *volatile &)transactionsBegin;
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
void TransactorImpl::FUN_00425060(Fesl::FeslUnknown_00422640 *transaction)
{
    if (transaction->id == activeTransaction)
        activeTransaction = 0;
    transaction->Reset();
}
