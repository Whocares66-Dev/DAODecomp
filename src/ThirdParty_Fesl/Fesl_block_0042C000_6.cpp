// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslStatService.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428480.h"
#include "Fesl/FeslUnknown_0041CBB0.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/TitleParameters.h"
#include "TransactorImpl.h"

extern const char *DAT_00BF1AA8;
extern Fesl::TitleParameters *DAT_00C1DA08;

typedef TransactorImpl::Transactions::base_type TransactionVector;

// The transaction vector's reserve (0x0042ED70) and push_back (0x0042F740) are out of line.
template <> void TransactionVector::reserve(size_type n);
template <> void TransactionVector::push_back();

// The list and the container allocator copy are inline here.
__forceinline Fesl::IntrusiveList::IntrusiveList() : count(0), head(0), tail(0)
{
}

__forceinline Fesl::FeslUnknown_0041CE70::FeslUnknown_0041CE70(const FeslUnknown_0041CE70 &other)
{
}

// From src/ThirdParty_Fesl/0x0042CD40_FUN_0042CD40.cpp
// FUNCTION: 0x0042CD40
void Fesl::FeslUnknown_00428480::FUN_0042CD40(FeslUnknown_0041F960 *fields, StatUpdate *updates, unsigned count)
{
    int id[8], key[16], prefix[16];
    const char *value = DAT_00BF1AA8;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x72616e6b);
    fields->FUN_00424690("TXN", value);
    unsigned i = 0;
    if (count > 0)
    {
        StatUpdate *update = updates;
        do
        {
            StatOwner owner = update->owner;
            if (owner.persona)
            {
                sprintf((char *)key, "u.%d.o", i);
                sprintf((char *)id, "%I64d", owner.persona);
                fields->FUN_00424690((char *)key, (char *)id);
                sprintf((char *)key, "u.%d.ot", i);
                fields->FUN_00424580((char *)key, owner.type);
            }
            sprintf((char *)prefix, "u.%d.", i);
            FUN_0042C2E0(fields, (char *)prefix, update->stats, update->count);
            ++i;
            ++update;
        } while (i < count);
    }
    fields->FUN_00424580("u.[]", count);
}

// Initializes the transactor's 32 handler slots and fills its transaction array to the configured count.
// From src/ThirdParty_Fesl/0x0042FA30_FUN_0042FA30.cpp
// NONMATCHING: 16 bytes differ; the handler-slot loop addresses each slot from +0x18 instead of +0x14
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

    const Fesl::FeslUnknown_0041CBB0 *parameters =
        static_cast<const Fesl::FeslUnknown_0041CBB0 *>(DAT_00C1DA08->GetFrameworkParameters());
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

    unk33C0 = Fesl::FUN_00423620();
    dispatchDepth = 0;
}
