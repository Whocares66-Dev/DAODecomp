// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslStatService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/RankingService.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/TitleParametersImpl.h"
#include "TransactorImpl.h"

typedef TransactorImpl::Transactions::base_type TransactionVector;

// The transaction vector's reserve (0x0042ED70), push_back (0x0042F740) and DoDestroyValues (0x0042E7F0) are out of
// line.
template <> void TransactionVector::reserve(size_type n);
template <> void TransactionVector::push_back();
template <> void TransactionVector::DoDestroyValues(value_type *first, value_type *last);

// The list and the container allocator copy are inline here.
__forceinline Fesl::IntrusiveList::IntrusiveList() : count(0), head(0), tail(0)
{
}

__forceinline Fesl::ContainerAllocator::ContainerAllocator(const ContainerAllocator &other)
{
}

// Initializes the transactor's 32 handler slots and fills its transaction array to the configured count.
// From src/ThirdParty_Fesl/0x0042FA30_FUN_0042FA30.cpp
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
